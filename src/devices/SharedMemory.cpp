#include "SharedMemory.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
#else
 #include <cerrno>
 #include <climits>
 #include <csignal>
 #include <ctime>
 #include <fcntl.h>
 #include <semaphore.h>
 #include <sys/mman.h>
 #include <sys/stat.h>
 #include <unistd.h>
#endif
#if JUCE_MAC
 #include <sys/event.h>
#endif

namespace root
{

#if JUCE_WINDOWS

static juce::String fullName (const juce::String& name)    { return "Local\\" + name; }    // for this person's programs only

std::unique_ptr<SharedMemory> SharedMemory::create (const juce::String& name, size_t size, bool mustBeNew)
{
    auto* mapping = CreateFileMappingW (INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, (DWORD) size, fullName (name).toWideCharPointer());
    if (mapping == nullptr)
        return nullptr;
    const bool wasThere = GetLastError() == ERROR_ALREADY_EXISTS;
    auto* memory = wasThere && mustBeNew ? nullptr : MapViewOfFile (mapping, FILE_MAP_ALL_ACCESS, 0, 0, size);
    if (memory == nullptr)
    {
        CloseHandle (mapping);
        return nullptr;
    }
    std::unique_ptr<SharedMemory> result (new SharedMemory());
    result->memory = memory;
    result->handle = mapping;
    result->size = size;
    return result;
}

std::unique_ptr<SharedMemory> SharedMemory::open (const juce::String& name, size_t size)
{
    auto* mapping = OpenFileMappingW (FILE_MAP_ALL_ACCESS, FALSE, fullName (name).toWideCharPointer());
    if (mapping == nullptr)
        return nullptr;
    auto* memory = MapViewOfFile (mapping, FILE_MAP_ALL_ACCESS, 0, 0, size);
    if (memory == nullptr)
    {
        CloseHandle (mapping);
        return nullptr;
    }
    std::unique_ptr<SharedMemory> result (new SharedMemory());
    result->memory = memory;
    result->handle = mapping;
    result->size = size;
    return result;
}

SharedMemory::~SharedMemory()
{
    if (memory != nullptr)
        UnmapViewOfFile (memory);
    if (handle != nullptr)
        CloseHandle (handle);
}

std::unique_ptr<SharedSignal> SharedSignal::create (const juce::String& name)
{
    std::unique_ptr<SharedSignal> result (new SharedSignal());
    result->handle = CreateEventW (nullptr, FALSE, FALSE, fullName (name).toWideCharPointer());
    return result->handle != nullptr ? std::move (result) : nullptr;
}

std::unique_ptr<SharedSignal> SharedSignal::open (const juce::String& name)
{
    std::unique_ptr<SharedSignal> result (new SharedSignal());
    result->handle = OpenEventW (EVENT_MODIFY_STATE | SYNCHRONIZE, FALSE, fullName (name).toWideCharPointer());
    return result->handle != nullptr ? std::move (result) : nullptr;
}

SharedSignal::~SharedSignal()
{
    if (handle != nullptr)
        CloseHandle (handle);
}

void SharedSignal::set() noexcept    { SetEvent (handle); }

bool SharedSignal::wait (double milliseconds) noexcept
{
    return WaitForSingleObject (handle, (DWORD) juce::jmax (1, juce::roundToInt (milliseconds))) == WAIT_OBJECT_0;
}

int ProcessWatch::ownId()                                       { return (int) GetCurrentProcessId(); }
ProcessWatch::ProcessWatch (int processId) : id (processId)     { handle = OpenProcess (SYNCHRONIZE, FALSE, (DWORD) processId); }
ProcessWatch::~ProcessWatch()                                   { if (handle != nullptr) CloseHandle (handle); }
bool ProcessWatch::isRunning() const                            { return handle != nullptr && WaitForSingleObject (handle, 0) == WAIT_TIMEOUT; }

#else

int ProcessWatch::ownId()                                       { return (int) getpid(); }
ProcessWatch::ProcessWatch (int processId) : id (processId)     {}
ProcessWatch::~ProcessWatch() = default;
bool ProcessWatch::isRunning() const                            { return kill (id, 0) == 0; }

static juce::String fullName (const juce::String& name)    { return "/" + name; }

static void* map (int file, size_t size)
{
    auto* memory = mmap (nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, file, 0);
    close (file);
    return memory == MAP_FAILED ? nullptr : memory;
}

std::unique_ptr<SharedMemory> SharedMemory::create (const juce::String& name, size_t size, bool mustBeNew)
{
    const auto path = fullName (name);
    const int file = shm_open (path.toRawUTF8(), O_RDWR | O_CREAT | (mustBeNew ? O_EXCL : 0), 0600);
    if (file < 0)
        return nullptr;
    struct stat info {};
    if (fstat (file, &info) != 0 || ((size_t) info.st_size < size && ftruncate (file, (off_t) size) != 0))
    {
        close (file);
        return nullptr;
    }
    std::unique_ptr<SharedMemory> result (new SharedMemory());
    result->memory = map (file, size);
    result->size = size;
    if (mustBeNew)
        result->ownName = path;
    return result->memory != nullptr ? std::move (result) : nullptr;
}

std::unique_ptr<SharedMemory> SharedMemory::open (const juce::String& name, size_t size)
{
    const int file = shm_open (fullName (name).toRawUTF8(), O_RDWR, 0600);
    struct stat info {};
    if (file < 0)
        return nullptr;
    if (fstat (file, &info) != 0 || (size_t) info.st_size < size)
    {
        close (file);
        return nullptr;
    }
    std::unique_ptr<SharedMemory> result (new SharedMemory());
    result->memory = map (file, size);
    result->size = size;
    return result->memory != nullptr ? std::move (result) : nullptr;
}

SharedMemory::~SharedMemory()
{
    if (memory != nullptr)
        munmap (memory, size);
    if (ownName.isNotEmpty())
        shm_unlink (ownName.toRawUTF8());
}

#if JUCE_MAC

// A Mac can't wait for a semaphore for a limited time, so the signal is a named pipe there, with a queue that wakes on it.
static juce::String pipePath (const juce::String& name)
{
    char folder[PATH_MAX] {};
    const auto length = confstr (_CS_DARWIN_USER_TEMP_DIR, folder, sizeof (folder));    // the same one for all this person's programs
    return (length > 0 && length <= sizeof (folder) ? juce::String::fromUTF8 (folder) : juce::String ("/tmp/")) + name;
}

std::unique_ptr<SharedSignal> SharedSignal::create (const juce::String& name)
{
    const auto path = pipePath (name);
    if (mkfifo (path.toRawUTF8(), 0600) != 0)
        return nullptr;
    auto result = open (name);
    if (result != nullptr)
        result->ownName = path;
    else
        unlink (path.toRawUTF8());
    return result;
}

std::unique_ptr<SharedSignal> SharedSignal::open (const juce::String& name)
{
    std::unique_ptr<SharedSignal> result (new SharedSignal());
    result->pipe = ::open (pipePath (name).toRawUTF8(), O_RDWR | O_NONBLOCK | O_CLOEXEC);
    result->queue = kqueue();
    struct kevent wanted;
    EV_SET (&wanted, result->pipe, EVFILT_READ, EV_ADD, 0, 0, nullptr);
    if (result->pipe < 0 || result->queue < 0 || kevent (result->queue, &wanted, 1, nullptr, 0, nullptr) != 0)
        return nullptr;
    return result;
}

SharedSignal::~SharedSignal()
{
    if (queue >= 0)
        close (queue);
    if (pipe >= 0)
        close (pipe);
    if (ownName.isNotEmpty())
        unlink (ownName.toRawUTF8());
}

void SharedSignal::set() noexcept
{
    const char one = 1;
    juce::ignoreUnused (write (pipe, &one, 1));   // if it's full, it's been set plenty
}

bool SharedSignal::wait (double milliseconds) noexcept
{
    const auto end = juce::Time::getMillisecondCounterHiRes() + milliseconds;
    for (;;)
    {
        const auto left = juce::jmax (0.0, end - juce::Time::getMillisecondCounterHiRes());
        timespec time {};
        time.tv_sec = (time_t) (left / 1000.0);
        time.tv_nsec = (long) ((left - 1000.0 * (double) time.tv_sec) * 1.0e6);
        struct kevent event;
        const int count = kevent (queue, nullptr, 0, &event, 1, &time);
        if (count > 0)
        {
            char all[64];
            while (read (pipe, all, sizeof (all)) == (ssize_t) sizeof (all)) {}
            return true;
        }
        if (count == 0 || errno != EINTR)
            return false;
    }
}

#else

std::unique_ptr<SharedSignal> SharedSignal::create (const juce::String& name)
{
    std::unique_ptr<SharedSignal> result (new SharedSignal());
    auto* made = sem_open (fullName (name).toRawUTF8(), O_CREAT | O_EXCL, 0600, 0);
    if (made == SEM_FAILED)
        return nullptr;
    result->handle = made;
    result->ownName = fullName (name);
    return result;
}

std::unique_ptr<SharedSignal> SharedSignal::open (const juce::String& name)
{
    std::unique_ptr<SharedSignal> result (new SharedSignal());
    auto* found = sem_open (fullName (name).toRawUTF8(), 0);
    if (found == SEM_FAILED)
        return nullptr;
    result->handle = found;
    return result;
}

SharedSignal::~SharedSignal()
{
    if (handle != nullptr)
        sem_close (static_cast<sem_t*> (handle));
    if (ownName.isNotEmpty())
        sem_unlink (ownName.toRawUTF8());
}

void SharedSignal::set() noexcept    { sem_post (static_cast<sem_t*> (handle)); }

bool SharedSignal::wait (double milliseconds) noexcept
{
    auto* signal = static_cast<sem_t*> (handle);
    timespec until {};
    clock_gettime (CLOCK_REALTIME, &until);
    const auto nanoseconds = until.tv_nsec + (long long) (milliseconds * 1.0e6);
    until.tv_sec += (time_t) (nanoseconds / 1000000000);
    until.tv_nsec = (long) (nanoseconds % 1000000000);
    int result = 0;
    while ((result = sem_timedwait (signal, &until)) != 0 && errno == EINTR) {}
    return result == 0;
}

#endif
#endif

} // namespace root

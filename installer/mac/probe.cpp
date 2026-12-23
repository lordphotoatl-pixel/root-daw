#include <sys/event.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstdio>
#include <cerrno>
#include <string>
#include <vector>
#include <algorithm>
#include <chrono>
static double now() { return std::chrono::duration<double, std::milli> (std::chrono::steady_clock::now().time_since_epoch()).count(); }
static bool waitFor (int kind, int q, int fd, double ms)
{
    int n;
    if (kind == 0) { timespec t { 0, (long) (ms * 1e6) }; struct kevent e; n = kevent (q, nullptr, 0, &e, 1, &t); }
    else { fd_set s; FD_ZERO (&s); FD_SET (fd, &s); timeval t { 0, (int) (ms * 1e3) }; n = select (fd + 1, &s, nullptr, nullptr, &t); }
    char all[64];
    if (n > 0) while (read (fd, all, 64) == 64) {}
    return n > 0;
}
int main()
{
    char dir[1024]; confstr (_CS_DARWIN_USER_TEMP_DIR, dir, 1024);
    printf ("folder %s\n", dir);
    for (int kind = 0; kind < 2; ++kind)
    {
        std::string a = std::string (dir) + "probe-a", b = std::string (dir) + "probe-b";
        unlink (a.c_str()); unlink (b.c_str());
        printf ("mkfifo %d %d\n", mkfifo (a.c_str(), 0600), mkfifo (b.c_str(), 0600));
        const bool child = fork() == 0;
        int in = open ((child ? a : b).c_str(), O_RDWR | O_NONBLOCK), out = open ((child ? b : a).c_str(), O_RDWR | O_NONBLOCK), q = kqueue();
        struct kevent e; EV_SET (&e, in, EVFILT_READ, EV_ADD, 0, 0, nullptr);
        int r = kevent (q, &e, 1, nullptr, 0, nullptr);
        if (r != 0 || in < 0 || out < 0) printf ("kevent %d errno %d in %d out %d\n", r, errno, in, out);
        char c = 1;
        if (child) { for (int i = 0; i < 1000; ++i) if (waitFor (kind, q, in, 200)) write (out, &c, 1); _exit (0); }
        usleep (100000);
        std::vector<double> times; int missed = 0;
        for (int i = 0; i < 1000; ++i) { usleep (500); double t = now(); write (out, &c, 1); if (! waitFor (kind, q, in, 200)) ++missed; times.push_back (now() - t); if (missed > 5) break; }
        std::sort (times.begin(), times.end());
        double t = now(); waitFor (kind, q, in, 3.3); double idle = now() - t;
        printf ("%s: missed %d median %.3f ms 99%% %.3f ms worst %.3f ms, a 3.3 ms wait took %.3f\n", kind ? "select" : "kqueue", missed, times[times.size() / 2], times[times.size() * 99 / 100], times.back(), idle);
    }
}

cmake_minimum_required(VERSION 3.22)

if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

project(Root VERSION 0.4.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Static runtime, so Root.exe runs on a clean Windows machine with nothing else installed.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# JUCE: use a local checkout when ROOT_JUCE_DIR is given, otherwise fetch the pinned release.
set(ROOT_JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout")
if(ROOT_JUCE_DIR)
    add_subdirectory("${ROOT_JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE" EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.15
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

set(ROOT_ENGINE_SOURCES
    src/engine/AudioData.cpp
    src/engine/MixRenderer.cpp
    src/engine/Engine.cpp
    src/engine/Project.cpp
    src/engine/Session.cpp
    src/engine/VoicePitch.cpp
    src/engine/Export.cpp
    src/engine/Loudness.cpp
    src/devices/Device.cpp
    src/devices/KilnMachines.cpp
    src/devices/Instruments.cpp
    src/devices/WestFold.cpp
    src/devices/EchoMachines.cpp
    src/devices/StompPedals.cpp
    src/devices/StompInstruments.cpp
    src/devices/NoteMachines.cpp)

set(ROOT_DEFINITIONS
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_ASIO=1
    JUCE_APPLICATION_NAME_STRING="Root"
    JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}")

juce_add_binary_data(RootAssets SOURCES
    assets/fonts/Barlow-Regular.ttf
    assets/fonts/Barlow-Medium.ttf
    assets/fonts/Barlow-SemiBold.ttf)

juce_add_binary_data(RootData HEADER_NAME RootData.h NAMESPACE RootData SOURCES
    assets/data/kiln-effects.json
    assets/data/kiln-instruments.json)

juce_add_gui_app(Root
    PRODUCT_NAME "Root"
    COMPANY_NAME "Root Audio"
    BUNDLE_ID "audio.root.daw"
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Root records from your audio inputs.")

target_sources(Root PRIVATE
    ${ROOT_ENGINE_SOURCES}
    src/Main.cpp
    src/ui/Theme.cpp
    src/ui/Launcher.cpp
    src/ui/TransportBar.cpp
    src/ui/Browser.cpp
    src/ui/Timeline.cpp
    src/ui/Mixer.cpp
    src/ui/Rack.cpp
    src/ui/Notes.cpp
    src/ui/Display.cpp
    src/ui/PitchEditor.cpp
    src/ui/Echo.cpp
    src/ui/Stomp.cpp
    src/ui/Dock.cpp
    src/ui/MainView.cpp)

target_include_directories(Root PRIVATE src)
target_compile_definitions(Root PRIVATE ${ROOT_DEFINITIONS})
target_link_libraries(Root PRIVATE
    RootAssets
    RootData
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)

option(ROOT_BUILD_TESTS "Build the engine tests" ON)
if(ROOT_BUILD_TESTS)
    juce_add_console_app(RootTests PRODUCT_NAME "RootTests")
    target_sources(RootTests PRIVATE ${ROOT_ENGINE_SOURCES} tests/EngineTests.cpp tests/DeviceTests.cpp tests/NoteTests.cpp tests/EchoTests.cpp tests/StompTests.cpp tests/MixTests.cpp)
    target_include_directories(RootTests PRIVATE src)
    target_compile_definitions(RootTests PRIVATE ${ROOT_DEFINITIONS} JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(RootTests PRIVATE
        RootData
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)
    enable_testing()
    add_test(NAME engine COMMAND RootTests)
endif()

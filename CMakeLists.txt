cmake_minimum_required(VERSION 3.22)

if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "The oldest macOS it runs on")

project(Root VERSION 0.7.0 LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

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
    src/engine/AudioGraph.cpp
    src/engine/MixRenderer.cpp
    src/engine/Engine.cpp
    src/engine/Bridge.cpp
    src/engine/Project.cpp
    src/engine/Session.cpp
    src/engine/VoicePitch.cpp
    src/engine/Export.cpp
    src/engine/Loudness.cpp
    src/engine/Presets.cpp
    src/devices/Plugins.cpp
    src/devices/RemotePlugin.cpp
    src/devices/SharedMemory.cpp
    src/devices/Device.cpp
    src/devices/KilnMachines.cpp
    src/devices/Instruments.cpp
    src/devices/WestFold.cpp
    src/devices/EchoMachines.cpp
    src/devices/StompPedals.cpp
    src/devices/StompInstruments.cpp
    src/devices/NoteMachines.cpp
    src/devices/RootMachines.cpp)

set(ROOT_DEFINITIONS
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_ASIO=1
    JUCE_PLUGINHOST_VST3=1
    JUCE_PLUGINHOST_AU=1
    JUCE_APPLICATION_NAME_STRING="Root"
    JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}")

juce_add_binary_data(RootAssets SOURCES
    assets/fonts/Inter-Regular.ttf
    assets/fonts/Inter-Medium.ttf
    assets/fonts/Inter-SemiBold.ttf)

juce_add_binary_data(RootData HEADER_NAME RootData.h NAMESPACE RootData SOURCES
    assets/data/kiln-effects.json
    assets/data/kiln-instruments.json)

juce_add_gui_app(Root
    PRODUCT_NAME "Root"
    COMPANY_NAME "Dark Tools"
    BUNDLE_ID "audio.root.daw"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon/root-1024.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon/root-128.png"
    DOCUMENT_EXTENSIONS root
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Root records from your audio inputs.")

target_sources(Root PRIVATE
    ${ROOT_ENGINE_SOURCES}
    src/Main.cpp
    src/ui/Glass.cpp
    src/ui/Magnets.cpp
    src/ui/GlassWindow.cpp
    src/ui/Theme.cpp
    src/ui/Controls.cpp
    src/ui/Dialogs.cpp
    src/ui/PluginWindows.cpp
    src/ui/Launcher.cpp
    src/ui/TransportBar.cpp
    src/ui/Browser.cpp
    src/ui/Timeline.cpp
    src/ui/Mixer.cpp
    src/ui/Rack.cpp
    src/ui/Routing.cpp
    src/ui/Notes.cpp
    src/ui/Display.cpp
    src/ui/PitchEditor.cpp
    src/ui/Echo.cpp
    src/ui/Stomp.cpp
    src/ui/Visuals.cpp
    src/ui/Inspector.cpp
    src/ui/Sidebar.cpp
    src/ui/Pages.cpp
    src/ui/Programs.cpp
    src/ui/MainView.cpp)

if(APPLE)
    target_sources(Root PRIVATE src/ui/MacWindow.mm)
    target_link_libraries(Root PRIVATE "-framework AVFoundation")
    # Plugins run in copies of Root. From inside an app of their own, they don't each get an icon in the Dock.
    set(ROOT_HELPER "$<TARGET_BUNDLE_DIR:Root>/Contents/Helpers/Root Plugins.app/Contents")
    configure_file(installer/mac/helper.plist.in helper.plist @ONLY)
    add_custom_command(TARGET Root POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${ROOT_HELPER}/MacOS"
        COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:Root>" "${ROOT_HELPER}/MacOS/Root Plugins"
        COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_BINARY_DIR}/helper.plist" "${ROOT_HELPER}/Info.plist"
        VERBATIM)
endif()
target_include_directories(Root PRIVATE src)
target_compile_definitions(Root PRIVATE ${ROOT_DEFINITIONS})
target_link_libraries(Root PRIVATE
    RootAssets
    RootData
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)

# Logic only takes Audio Units.
set(ROOT_BRIDGE_FORMATS VST3)
if(APPLE)
    list(APPEND ROOT_BRIDGE_FORMATS AU)
endif()

# The Root Bridge: goes into other DAWs, and carries sound between them and Root.
juce_add_plugin(RootBridge
    PRODUCT_NAME "Root Bridge"
    COMPANY_NAME "Dark Tools"
    BUNDLE_ID audio.root.bridge
    PLUGIN_MANUFACTURER_CODE Root
    PLUGIN_CODE Rbrg
    FORMATS ${ROOT_BRIDGE_FORMATS}
    VST3_CATEGORIES Fx Tools
    VST3_AUTO_MANIFEST FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(RootBridge PRIVATE src/bridge/RootBridge.cpp src/engine/Bridge.cpp src/devices/SharedMemory.cpp)
target_include_directories(RootBridge PRIVATE src)
target_compile_definitions(RootBridge PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(RootBridge PRIVATE juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

option(ROOT_BUILD_TESTS "Build the engine tests" ON)
if(ROOT_BUILD_TESTS)
    juce_add_console_app(RootTests PRODUCT_NAME "RootTests")
    target_sources(RootTests PRIVATE ${ROOT_ENGINE_SOURCES} tests/EngineTests.cpp tests/DeviceTests.cpp tests/NoteTests.cpp tests/EchoTests.cpp tests/StompTests.cpp tests/MixTests.cpp tests/PluginTests.cpp tests/GraphTests.cpp tests/RoutingTests.cpp tests/BridgeTests.cpp tests/MagnetTests.cpp src/ui/Magnets.cpp)
    target_include_directories(RootTests PRIVATE src)
    target_compile_definitions(RootTests PRIVATE ${ROOT_DEFINITIONS} JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(RootTests PRIVATE
        RootData
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

    # A small plugin to try the plugin hosting on, delays, crashes and all.
    juce_add_plugin(RootTestPlugin
        PRODUCT_NAME "Root Test Plugin"
        COMPANY_NAME "Dark Tools"
        BUNDLE_ID com.rootaudio.testplugin
        PLUGIN_MANUFACTURER_CODE Root
        PLUGIN_CODE Rtst
        FORMATS VST3
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        VST3_AUTO_MANIFEST FALSE
        COPY_PLUGIN_AFTER_BUILD FALSE)
    target_sources(RootTestPlugin PRIVATE tests/TestPlugin.cpp)
    target_compile_definitions(RootTestPlugin PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
    target_link_libraries(RootTestPlugin PRIVATE juce::juce_audio_utils PUBLIC juce::juce_recommended_config_flags)
    add_dependencies(RootTests RootTestPlugin_VST3 RootBridge_VST3)
    get_target_property(ROOT_BRIDGE_PATH RootBridge_VST3 JUCE_PLUGIN_ARTEFACT_FILE)
    get_target_property(ROOT_TEST_PLUGIN_PATH RootTestPlugin_VST3 JUCE_PLUGIN_ARTEFACT_FILE)
    target_compile_definitions(RootTests PRIVATE ROOT_TEST_PLUGIN="${ROOT_TEST_PLUGIN_PATH}" ROOT_BRIDGE_PLUGIN="${ROOT_BRIDGE_PATH}")

    enable_testing()
    add_test(NAME engine COMMAND RootTests)
endif()

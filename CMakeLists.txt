cmake_minimum_required(VERSION 3.22)

if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "The oldest macOS it runs on")

project(Root VERSION 0.8.5 LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJC OBJCXX)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# On a Mac, a program and a plugin that show each other their insides end up sharing them. Two copies of JUCE that do so crash.
if(APPLE)
    foreach(language C CXX OBJC OBJCXX)
        set(CMAKE_${language}_VISIBILITY_PRESET hidden)
    endforeach()
    set(CMAKE_VISIBILITY_INLINES_HIDDEN ON)
endif()

# Static runtime, so Root.exe runs on a clean Windows machine with nothing else installed.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# JUCE: use a local checkout when ROOT_JUCE_DIR is given, otherwise fetch the pinned release.
set(ROOT_JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout")
if(TARGET juce::juce_core)
    # Soul's build has it already.
elseif(ROOT_JUCE_DIR)
    add_subdirectory("${ROOT_JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE" EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        8.0.15
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

# What makes and reads kinds of audio file that JUCE can't. See third_party/README.txt.
set(ROOT_OPUS_DIR "" CACHE PATH "Path to a local checkout of Opus")
set(OPUS_BUILD_TESTING OFF)
set(OPUS_BUILD_PROGRAMS OFF)
set(OPUS_INSTALL_PKG_CONFIG_MODULE OFF)
set(OPUS_INSTALL_CMAKE_CONFIG_MODULE OFF)
set(OPUS_STATIC_RUNTIME ON)
if(ROOT_OPUS_DIR)
    add_subdirectory("${ROOT_OPUS_DIR}" "${CMAKE_BINARY_DIR}/opus" EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(opus
        GIT_REPOSITORY https://github.com/xiph/opus.git
        GIT_TAG        v1.5.2
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(opus)
endif()

file(GLOB ROOT_CODEC_SOURCES CONFIGURE_DEPENDS third_party/lame/libmp3lame/*.c third_party/alac/*.c third_party/alac/*.cpp
    third_party/faad2/libfaad/*.c third_party/minimp3/*.c third_party/dr_libs/*.c)
add_library(RootCodecs STATIC ${ROOT_CODEC_SOURCES})
target_include_directories(RootCodecs PUBLIC third_party/lame/include third_party/alac third_party/faad2/include third_party/minimp3 third_party/dr_libs PRIVATE third_party/lame third_party/lame/libmp3lame third_party/faad2/libfaad)
target_compile_definitions(RootCodecs PRIVATE HAVE_CONFIG_H=1 TARGET_RT_LITTLE_ENDIAN=1 $<$<BOOL:${WIN32}>:_CRT_SECURE_NO_WARNINGS>)
file(GLOB ROOT_FAAD_SOURCES CONFIGURE_DEPENDS third_party/faad2/libfaad/*.c)
set_source_files_properties(${ROOT_FAAD_SOURCES} PROPERTIES COMPILE_DEFINITIONS "HAVE_INTTYPES_H=1;HAVE_MEMCPY=1;HAVE_STRING_H=1;HAVE_SYS_TYPES_H=1;HAVE_LRINTF=1;APPLY_DRC;PACKAGE_VERSION=\"2.11\"")
target_compile_options(RootCodecs PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/W0> $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-w>)
target_link_libraries(RootCodecs PUBLIC opus $<$<BOOL:${WIN32}>:mfplat$<SEMICOLON>mfreadwrite$<SEMICOLON>mfuuid$<SEMICOLON>shlwapi>)

# Machines from open-source projects. See third_party/README.md. Their own code, changed only where README says, so without our warnings.
file(GLOB ROOT_THIRD_PARTY CONFIGURE_DEPENDS
    third_party/airwindows/*.cpp
    third_party/guitarix/*.cpp third_party/guitarix/zita/*.cc
    third_party/ladspa/swh/*.c third_party/ladspa/swh/*/*.c third_party/ladspa/tap/*.c
    third_party/ladspa/cmt/*.cpp third_party/ladspa/cmt/freeverb/*.cpp third_party/ladspa/cmt/freeverb/Components/*.cpp third_party/ladspa/wah/*.cc
    src/more/faust/*.cpp
    third_party/mda/*.cpp
    third_party/plaits_braids/*.cpp third_party/plaits_braids/*/*.cc third_party/plaits_braids/*/*/*.cc third_party/plaits_braids/*/*/*/*.cc)
file(GLOB ROOT_MORE_SOURCES CONFIGURE_DEPENDS src/more/*.cpp)
add_library(RootThirdParty STATIC ${ROOT_THIRD_PARTY})
target_include_directories(RootThirdParty PUBLIC third_party PRIVATE
    third_party/airwindows third_party/ladspa third_party/ladspa/swh third_party/ladspa/cmt third_party/mda third_party/plaits_braids)
target_compile_definitions(RootThirdParty PUBLIC _USE_MATH_DEFINES NOMINMAX _CRT_SECURE_NO_WARNINGS)
file(GLOB_RECURSE ROOT_MODULES third_party/plaits_braids/*.cc)
set_source_files_properties(${ROOT_MODULES} PROPERTIES COMPILE_DEFINITIONS TEST=1)
if(MSVC)
    target_compile_options(RootThirdParty PRIVATE /w /bigobj)
    set_source_files_properties(${ROOT_MORE_SOURCES} PROPERTIES COMPILE_OPTIONS "/w;/bigobj")
else()
    target_compile_options(RootThirdParty PRIVATE -w)
    set_source_files_properties(${ROOT_MORE_SOURCES} PROPERTIES COMPILE_OPTIONS "-w")
endif()

set(ROOT_ENGINE_SOURCES
    src/engine/AudioData.cpp
    src/engine/Codecs.cpp
    src/engine/Recovery.cpp
    src/engine/MixCheck.cpp
    src/engine/AudioGraph.cpp
    src/engine/MixRenderer.cpp
    src/engine/Engine.cpp
    src/engine/Bridge.cpp
    src/engine/Remote.cpp
    src/engine/Inbox.cpp
    src/engine/Project.cpp
    src/engine/Session.cpp
    src/engine/Templates.cpp
    src/engine/AutoMix.cpp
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
    src/devices/Poor.cpp
    src/devices/StompPedals.cpp
    src/devices/StompInstruments.cpp
    src/devices/NoteMachines.cpp
    src/devices/RootMachines.cpp
    src/devices/Mastering.cpp
    ${ROOT_MORE_SOURCES})

set(ROOT_UI_SOURCES
    src/ui/Glass.cpp
    src/ui/Magnets.cpp
    src/ui/GlassWindow.cpp
    src/ui/Theme.cpp
    src/ui/Cursor.cpp
    src/ui/Typing.cpp
    src/ui/Controls.cpp
    src/ui/Dialogs.cpp
    src/ui/TemplateWindow.cpp
    src/ui/Guide.cpp
    src/ui/Help.cpp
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
    src/ui/MasterView.cpp
    src/ui/Sidebar.cpp
    src/ui/Pages.cpp
    src/ui/Programs.cpp
    src/ui/RemoteDesk.cpp
    src/ui/MainView.cpp)

if(APPLE)
    list(APPEND ROOT_ENGINE_SOURCES src/engine/CodecsMac.cpp)
    list(APPEND ROOT_UI_SOURCES src/ui/MacWindow.mm)
    link_libraries("-framework AVFoundation" "-framework AudioToolbox")
endif()

set(ROOT_DEFINITIONS
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_USE_MP3AUDIOFORMAT=1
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
    assets/data/kiln-instruments.json
    assets/data/more-machines.json
    assets/data/templates.json
    assets/data/help.json)

juce_add_gui_app(Root
    PRODUCT_NAME "Root"
    COMPANY_NAME "Shenaniganz"
    BUNDLE_ID "audio.root.daw"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon/root-1024.png"
    ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/assets/icon/root-128.png"
    DOCUMENT_EXTENSIONS root
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "Root records from your audio inputs.")

target_sources(Root PRIVATE
    ${ROOT_ENGINE_SOURCES}
    ${ROOT_UI_SOURCES}
    src/Main.cpp)

if(APPLE)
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
    RootCodecs
    RootThirdParty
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
    COMPANY_NAME "Shenaniganz"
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
    target_sources(RootTests PRIVATE ${ROOT_ENGINE_SOURCES} tests/EngineTests.cpp tests/DeviceTests.cpp tests/NoteTests.cpp tests/EchoTests.cpp tests/StompTests.cpp tests/MixTests.cpp tests/MasteringTests.cpp tests/TemplateTests.cpp tests/RecoveryTests.cpp tests/PluginTests.cpp tests/GraphTests.cpp tests/RoutingTests.cpp tests/BridgeTests.cpp tests/RemoteTests.cpp
        tests/InboxTests.cpp tests/MagnetTests.cpp tests/Hand.cpp tests/UiTests.cpp ${ROOT_UI_SOURCES})
    target_include_directories(RootTests PRIVATE src)
    target_compile_definitions(RootTests PRIVATE ${ROOT_DEFINITIONS} JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(RootTests PRIVATE
        RootAssets
        RootData
        RootCodecs
        RootThirdParty
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

    # A small plugin to try the plugin hosting on, delays, crashes and all.
    juce_add_plugin(RootTestPlugin
        PRODUCT_NAME "Root Test Plugin"
        COMPANY_NAME "Shenaniganz"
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

# Soul inside Root's own engine. In Soul's own build the plugin comes from there; in this one, the environment variable SOUL_PLUGIN says where it is.
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/soul/native/tests/InRoot.cpp" AND (ROOT_BUILD_TESTS OR TARGET SoulPlugin_VST3))
    juce_add_console_app(SoulInRoot PRODUCT_NAME "SoulInRoot")
    set_target_properties(SoulInRoot PROPERTIES EXCLUDE_FROM_ALL TRUE)
    target_sources(SoulInRoot PRIVATE ${ROOT_ENGINE_SOURCES} soul/native/Shared.cpp soul/native/tests/InRoot.cpp)
    target_include_directories(SoulInRoot PRIVATE src)
    target_compile_definitions(SoulInRoot PRIVATE ${ROOT_DEFINITIONS} JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(SoulInRoot PRIVATE RootData RootCodecs RootThirdParty juce::juce_audio_utils juce::juce_dsp juce::juce_events
        juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
    if(TARGET SoulPlugin_VST3)
        get_target_property(SOUL_PLUGIN_PATH SoulPlugin_VST3 JUCE_PLUGIN_ARTEFACT_FILE)
        target_compile_definitions(SoulInRoot PRIVATE SOUL_PLUGIN="${SOUL_PLUGIN_PATH}")
        add_dependencies(SoulInRoot SoulPlugin_VST3)
    endif()
endif()

# Measures the machines in third_party, for tools/more/catalogue.py. Only needed when adding to them.
option(ROOT_BUILD_TOOLS "Build MoreTool" OFF)
if(ROOT_BUILD_TOOLS)
    juce_add_console_app(MoreTool PRODUCT_NAME "MoreTool")
    target_sources(MoreTool PRIVATE ${ROOT_ENGINE_SOURCES} tools/more/MoreTool.cpp)
    target_include_directories(MoreTool PRIVATE src)
    target_compile_definitions(MoreTool PRIVATE ${ROOT_DEFINITIONS} JUCE_MODAL_LOOPS_PERMITTED=1)
    target_link_libraries(MoreTool PRIVATE RootData RootThirdParty juce::juce_audio_utils juce::juce_dsp juce::juce_events juce::juce_recommended_config_flags)
endif()

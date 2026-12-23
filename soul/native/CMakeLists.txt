cmake_minimum_required(VERSION 3.22)
if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

# Soul is a program of its own, built apart from Root so that neither can break the other. It borrows three small files from Root.
project(Soul VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:C,CXX>:/MP>)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(ROOT_JUCE_DIR "" CACHE PATH "Path to a local JUCE checkout")
include(FetchContent)
if(ROOT_JUCE_DIR)
    add_subdirectory("${ROOT_JUCE_DIR}" "${CMAKE_BINARY_DIR}/JUCE" EXCLUDE_FROM_ALL)
else()
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.15 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

# On Windows the pages are shown by Edge's WebView2, which is part of Windows 10 and 11. Its loader is linked in, so there's no extra DLL.
set(SOUL_WEB JUCE_WEB_BROWSER=0)
set(SOUL_WEBVIEW FALSE)
if(WIN32)
    FetchContent_Declare(webview2 URL https://www.nuget.org/api/v2/package/Microsoft.Web.WebView2/1.0.3485.44 DOWNLOAD_NAME webview2.zip
        SOURCE_DIR "${CMAKE_BINARY_DIR}/packages/Microsoft.Web.WebView2.1.0.3485.44")
    FetchContent_MakeAvailable(webview2)
    set(JUCE_WEBVIEW2_PACKAGE_LOCATION "${CMAKE_BINARY_DIR}/packages" CACHE PATH "" FORCE)
    set(SOUL_WEB JUCE_WEB_BROWSER=1 JUCE_USE_WIN_WEBVIEW2=1 JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1)
    set(SOUL_WEBVIEW TRUE)
endif()

if(APPLE)
    set(SOUL_WEB JUCE_WEB_BROWSER=1)
endif()

set(ROOT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/../../src")
set(SHARED_SOURCES Shared.cpp "${ROOT_SOURCES}/engine/Bridge.cpp" "${ROOT_SOURCES}/devices/SharedMemory.cpp")
set(CLIENT "${CMAKE_CURRENT_SOURCE_DIR}/../dist")
file(GLOB PAGES CONFIGURE_DEPENDS "${CLIENT}/*")
if(NOT PAGES)
    message(FATAL_ERROR "Build the pages first: npm ci && node build.mjs in the soul folder")
endif()
juce_add_binary_data(SoulPages HEADER_NAME SoulPages.h NAMESPACE SoulPages SOURCES ${PAGES})
juce_add_binary_data(SoulFonts HEADER_NAME SoulFonts.h NAMESPACE SoulFonts SOURCES ../client/fonts/Inter-Regular.ttf ../client/fonts/Inter-SemiBold.ttf)
set_target_properties(SoulPages SoulFonts PROPERTIES POSITION_INDEPENDENT_CODE ON)

juce_add_gui_app(SoulApp
    PRODUCT_NAME "Soul" COMPANY_NAME "Dark Tools" BUNDLE_ID "audio.darktools.soul"
    MICROPHONE_PERMISSION_ENABLED TRUE MICROPHONE_PERMISSION_TEXT "So people in your studio can hear you, when you turn your microphone on." NEEDS_WEBVIEW2 ${SOUL_WEBVIEW}
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/icon/soul-1024.png" ICON_SMALL "${CMAKE_CURRENT_SOURCE_DIR}/icon/soul-128.png")
target_sources(SoulApp PRIVATE ${SHARED_SOURCES} App.cpp Companion.cpp LocalServer.cpp Look.cpp)
target_include_directories(SoulApp PRIVATE "${ROOT_SOURCES}")
target_compile_definitions(SoulApp PRIVATE ${SOUL_WEB} JUCE_USE_CURL=0 JUCE_REPORT_APP_USAGE=0 JUCE_APPLICATION_NAME_STRING="Soul" JUCE_APPLICATION_VERSION_STRING="${PROJECT_VERSION}")
target_link_libraries(SoulApp PRIVATE SoulPages SoulFonts juce::juce_gui_extra juce::juce_audio_basics juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
if(WIN32)
    target_link_libraries(SoulApp PRIVATE crypt32 dwmapi)
endif()

juce_add_plugin(SoulPlugin
    PRODUCT_NAME "Soul" COMPANY_NAME "Dark Tools" BUNDLE_ID audio.darktools.soul.plugin NEEDS_WEBVIEW2 ${SOUL_WEBVIEW}
    PLUGIN_MANUFACTURER_CODE Dktl PLUGIN_CODE Soul FORMATS VST3 VST3_CATEGORIES Fx Network
    VST3_AUTO_MANIFEST FALSE COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(SoulPlugin PRIVATE ${SHARED_SOURCES} Plugin.cpp Look.cpp)
target_include_directories(SoulPlugin PRIVATE "${ROOT_SOURCES}")
target_compile_definitions(SoulPlugin PUBLIC ${SOUL_WEB} JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_REPORT_APP_USAGE=0)
target_link_libraries(SoulPlugin PRIVATE SoulFonts juce::juce_audio_utils juce::juce_gui_extra PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)

option(SOUL_BUILD_TESTS "Build the tests" ON)
if(SOUL_BUILD_TESTS)
    juce_add_console_app(SoulTests PRODUCT_NAME "SoulTests")
    target_sources(SoulTests PRIVATE ${SHARED_SOURCES} Companion.cpp LocalServer.cpp tests/SoulTests.cpp)
    target_include_directories(SoulTests PRIVATE "${ROOT_SOURCES}" "${CMAKE_CURRENT_SOURCE_DIR}")
    get_target_property(SOUL_PLUGIN_PATH SoulPlugin_VST3 JUCE_PLUGIN_ARTEFACT_FILE)
    target_compile_definitions(SoulTests PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_PLUGINHOST_VST3=1 JUCE_MODAL_LOOPS_PERMITTED=1 SOUL_PLUGIN="${SOUL_PLUGIN_PATH}")
    target_link_libraries(SoulTests PRIVATE SoulPages juce::juce_audio_utils juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
    if(WIN32)
        target_link_libraries(SoulTests PRIVATE crypt32)
    endif()
    add_dependencies(SoulTests SoulPlugin_VST3)

    # Soul inside Root's own engine.
    file(GLOB ROOT_ENGINE CONFIGURE_DEPENDS "${ROOT_SOURCES}/engine/*.cpp" "${ROOT_SOURCES}/devices/*.cpp")
    juce_add_binary_data(SoulRootData HEADER_NAME RootData.h NAMESPACE RootData SOURCES ../../assets/data/kiln-effects.json ../../assets/data/kiln-instruments.json)
    juce_add_console_app(SoulInRoot PRODUCT_NAME "SoulInRoot")
    target_sources(SoulInRoot PRIVATE ${ROOT_ENGINE} Shared.cpp tests/InRoot.cpp)
    target_include_directories(SoulInRoot PRIVATE "${ROOT_SOURCES}")
    target_compile_definitions(SoulInRoot PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_PLUGINHOST_VST3=1 JUCE_MODAL_LOOPS_PERMITTED=1 JUCE_APPLICATION_NAME_STRING="Root" JUCE_APPLICATION_VERSION_STRING="0" SOUL_PLUGIN="${SOUL_PLUGIN_PATH}")
    target_link_libraries(SoulInRoot PRIVATE SoulRootData juce::juce_audio_utils juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
    add_dependencies(SoulInRoot SoulPlugin_VST3)
endif()

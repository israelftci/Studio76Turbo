# Creado por Israel Torres
# El día 26/11/2026 20:08
# alientostd@gmail.com

cmake_minimum_required(VERSION 3.25.0)

project(Studio76Turbo VERSION 1.0.0 LANGUAGES CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "Studio 76 Turbo solo se compila para procesadores de 64 bits.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_WAYLAND_SUPPORT OFF CACHE BOOL "" FORCE)
set(SMTG_CREATE_PLUGIN_LINK OFF CACHE BOOL "" FORCE)
set(SMTG_RUN_VST_VALIDATOR OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_AUV2_BUILDS ON CACHE BOOL "" FORCE)

set(VST3_SDK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/vst3sdk")
set(CLAP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dependencias/clap")

if(MSVC)
    set(PLUGIN_COMPILE_FLAGS /EHs-c- /GR- /Gy /Gw)
    set(PLUGIN_LINK_FLAGS)
    set(PLUGIN_RELEASE_LINK_FLAGS)
else()
    set(PLUGIN_COMPILE_FLAGS
        -fno-exceptions
        -fno-rtti
        -fvisibility=hidden
        -ffunction-sections
        -fdata-sections
        -ffp-contract=off)
    if(APPLE)
        set(PLUGIN_LINK_FLAGS -Wl,-dead_strip)
    else()
        set(PLUGIN_LINK_FLAGS -Wl,--gc-sections)
    endif()
    set(PLUGIN_RELEASE_LINK_FLAGS $<$<CONFIG:Release>:-s>)
endif()

add_subdirectory("${VST3_SDK_DIR}" "${CMAKE_BINARY_DIR}/vst3sdk")

if(WIN32)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/dllmain.cpp")
elseif(APPLE)
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/macmain.cpp")
else()
    set(VST3_ENTRY_SOURCE "${VST3_SDK_DIR}/public.sdk/source/main/linuxmain.cpp")
endif()

set(VST3_SOURCES
    Studio76Turbo.h
    Studio76TurboProc.cpp
    Studio76TurboVST3.cpp
    "${VST3_SDK_DIR}/public.sdk/source/vst/vstsinglecomponenteffect.cpp"
    "${VST3_ENTRY_SOURCE}")

smtg_add_vst3plugin(Studio76Turbo
    PACKAGE_NAME "Studio 76 Turbo"
    SOURCES_LIST ${VST3_SOURCES})

target_include_directories(Studio76Turbo PRIVATE "${VST3_SDK_DIR}")
target_compile_features(Studio76Turbo PRIVATE cxx_std_17)
target_compile_options(Studio76Turbo PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(Studio76Turbo PRIVATE
    ${PLUGIN_LINK_FLAGS}
    ${PLUGIN_RELEASE_LINK_FLAGS})
target_link_libraries(Studio76Turbo PRIVATE sdk)

add_library(Studio76TurboCLAP MODULE
    Studio76Turbo.h
    Studio76TurboProc.cpp
    Studio76TurboCLAP.cpp)

set_target_properties(Studio76TurboCLAP PROPERTIES
    PREFIX ""
    SUFFIX ".clap"
    OUTPUT_NAME "Studio 76 Turbo"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/CLAP")

target_include_directories(Studio76TurboCLAP PRIVATE "${CLAP_DIR}/include")
target_compile_features(Studio76TurboCLAP PRIVATE cxx_std_17)
target_compile_options(Studio76TurboCLAP PRIVATE ${PLUGIN_COMPILE_FLAGS})
target_link_options(Studio76TurboCLAP PRIVATE
    ${PLUGIN_LINK_FLAGS}
    ${PLUGIN_RELEASE_LINK_FLAGS})

if(APPLE AND XCODE)
    include(SMTG_AddVST3AuV2)
    smtg_target_add_auv2(Studio76TurboAU
        BUNDLE_NAME "Studio 76 Turbo"
        BUNDLE_IDENTIFIER com.alientostudio.studio76turbo.audiounit
        INFO_PLIST_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/au-info.plist"
        VST3_PLUGIN_TARGET Studio76Turbo)
    target_sources(Studio76TurboAU PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Studio76TurboAU.cpp")
endif()

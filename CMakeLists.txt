cmake_minimum_required(VERSION 3.10)
project(freeuiohook VERSION 1.0.0 LANGUAGES C)

# Project options
option(BUILD_SHARED_LIBS "Build shared library" ON)
option(BUILD_DEMO "Build demonstration programs" ON)
option(BUILD_TESTS "Build test programs" OFF)

# C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Configure header
configure_file(
    ${CMAKE_SOURCE_DIR}/include/uiohook/config.h.in
    ${CMAKE_BINARY_DIR}/include/uiohook/config.h
)

# Platform detection
if(WIN32)
    set(UIOHOOK_PLATFORM "windows")
elseif(APPLE)
    set(UIOHOOK_PLATFORM "darwin")
elseif(UNIX)
    set(UIOHOOK_PLATFORM "x11")
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

# Source files
set(UIOHOOK_COMMON_SOURCES
    src/common/event_queue.c
    src/common/logger.c
)

if(WIN32)
    set(UIOHOOK_PLATFORM_SOURCES
        src/windows/hook_windows.c
        src/windows/input_helper.c
        src/windows/post_event_windows.c
        src/windows/system_properties.c
    )
endif()

# Library target
add_library(uiohook
    ${UIOHOOK_COMMON_SOURCES}
    ${UIOHOOK_PLATFORM_SOURCES}
)

target_include_directories(uiohook
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src/common
        ${CMAKE_SOURCE_DIR}/src/${UIOHOOK_PLATFORM}
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(uiohook PRIVATE user32)
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(uiohook PRIVATE /W4)
else()
    target_compile_options(uiohook PRIVATE -Wall -Wextra -pedantic)
endif()

# Demo programs
if(BUILD_DEMO)
    add_subdirectory(demo)
endif()

# Tests
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

# Installation
install(TARGETS uiohook
    EXPORT uiohook-targets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

install(DIRECTORY include/uiohook
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

install(FILES ${CMAKE_BINARY_DIR}/include/uiohook/config.h
    DESTINATION include/uiohook
)

# Export targets
install(EXPORT uiohook-targets
    FILE uiohook-config.cmake
    NAMESPACE uiohook::
    DESTINATION lib/cmake/uiohook
)

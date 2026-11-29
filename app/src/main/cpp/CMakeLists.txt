cmake_minimum_required(VERSION 3.22.1)
project(zomasurvadh)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Android native app glue
add_library(native_app_glue STATIC
    ${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c)
target_include_directories(native_app_glue PUBLIC
    ${ANDROID_NDK}/sources/android/native_app_glue)

# Game sources
file(GLOB_RECURSE GAME_SOURCES
    "engine/*.cpp"
    "game/*.cpp"
    "ui/*.cpp"
    "main.cpp"
)
list(APPEND GAME_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/TextureManager.cpp"
)

add_library(zomasurvadh SHARED ${GAME_SOURCES})

target_include_directories(zomasurvadh PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/game
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

target_link_libraries(zomasurvadh
    native_app_glue
    android
    log
    EGL
    GLESv2
    OpenSLES
    m
)

# Required for NativeActivity
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -u ANativeActivity_onCreate")

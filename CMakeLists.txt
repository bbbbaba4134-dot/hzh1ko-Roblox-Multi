cmake_minimum_required(VERSION 3.20)
project(RobloxMulti LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(RobloxMulti WIN32
    src/main.cpp
    src/singleton_closer.cpp
    src/process.cpp
)

target_link_libraries(RobloxMulti PRIVATE
    ntdll
    comctl32
    msimg32
    shell32
    gdi32
    user32
)

target_compile_definitions(RobloxMulti PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(MSVC)
    target_compile_options(RobloxMulti PRIVATE /W4 /utf-8)
    target_link_options(RobloxMulti PRIVATE /MANIFEST:EMBED /MANIFESTINPUT:${CMAKE_SOURCE_DIR}/app.manifest)
endif()

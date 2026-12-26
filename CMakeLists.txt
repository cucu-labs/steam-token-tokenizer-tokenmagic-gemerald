cmake_minimum_required(VERSION 3.20)
project(steam_token_loader VERSION 1.0.0 LANGUAGES CXX RC)

if(NOT WIN32)
  message(FATAL_ERROR "windows 10+ goddamn it")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_library(loader_core src/token.cpp src/vdf.cpp src/platform.cpp)
target_include_directories(loader_core PUBLIC src PRIVATE third_party)
target_compile_definitions(loader_core PUBLIC UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX _WIN32_WINNT=0x0A00)
target_link_libraries(loader_core PUBLIC crypt32 advapi32 shell32 ole32)

add_executable(steam-token-loader src/main.cpp src/app.rc)
target_link_libraries(steam-token-loader PRIVATE loader_core)

if(MSVC)
  target_link_options(steam-token-loader PRIVATE /MANIFEST:NO)
  target_compile_options(loader_core PRIVATE /W4 /utf-8 /permissive- /EHsc)
  target_compile_options(steam-token-loader PRIVATE /W4 /utf-8 /permissive- /EHsc)
endif()


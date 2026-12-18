cmake_minimum_required(VERSION 3.20)
project(Pixel CXX)

# Force the C++ standard to C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler flags (Debug mode, colors)
add_compile_options(-fdiagnostics-color=always -pedantic-errors)

# Tell CMake where to look for header files (Fixing the old -Idep flag)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/dep)

# Automatically find all .cpp files in the project root directory
file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# Exclude source files that might be sitting inside 'dep' folder 
list(FILTER SOURCES EXCLUDE REGEX "${CMAKE_CURRENT_SOURCE_DIR}/dep/.*")

# Define final executable output name
add_executable(Pixel ${SOURCES})
# Add WIN32 after Pixel to hide terminal

target_precompile_headers(Pixel PRIVATE 
    <SDL3/SDL.h>
    <SDL3IMG/SDL_image.h>
    <SDL3TTF/SDL_ttf.h>
    <curl/include/curl/curl.h>
    <nlohmann/json.hpp>
)
# if(WIN32)
# target_precompile_headers(Pixel PRIVATE 
#     <windows.h>
#     <openssl/evp.h>
#     <openssl/rand.h>
#     <yaml-cpp/yaml.h>
#     <omp/HandEvaluator.h>
#     <omp/EquityCalculator.h>
#     "${CMAKE_CURRENT_SOURCE_DIR}/dep/nlohmann/json.hpp"
# )
# elseif(UNIX AND NOT APPLE)
# target_precompile_headers(Pixel PRIVATE 
#     <X11/Xlib.h>
#     <X11/keysym.h>
#     <openssl/evp.h>
#     <openssl/rand.h>
#     <yaml-cpp/yaml.h>
#     "${CMAKE_CURRENT_SOURCE_DIR}/dep/nlohmann/json.hpp"
# )
# endif()

set_target_properties(Pixel PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/.."
)

# Link precompiled static library to executable
target_link_libraries(Pixel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dep/SDL3/libSDL3.dll.a)
target_link_libraries(Pixel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dep/SDL3IMG/libSDL3_image.dll.a)
target_link_libraries(Pixel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dep/SDL3TTF/libSDL3_ttf.dll.a)
target_link_libraries(Pixel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/dep/curl/libcurl.dll.a)
# target_link_options(Pixel PRIVATE -static-libgcc -static-libstdc++ -Wl,-Bstatic,--whole-archive -lwinpthread -Wl,--no-whole-archive)

# If project uses Windows specific libraries like X11 on Linux, link them here
if(UNIX AND NOT APPLE)
    target_link_libraries(Pixel PRIVATE X11)
endif()

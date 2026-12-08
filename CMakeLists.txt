# Otari Encounter Roster
#
# Project layout:
#   CMakeLists.txt
#   app/main.cpp          program entry point
#   include/*.h           headers (one per class, plus the roster functions)
#   src/*.cpp             sources (one per class, plus the roster functions)
#
# Build and run:
#   cmake -S . -B build
#   cmake --build build
#   ./build/otari_roster
#
# Debug builds are the default, so GDB has symbols with no extra flags:
#   gdb ./build/otari_roster

cmake_minimum_required(VERSION 3.20)
project(otari_roster LANGUAGES CXX)

# Stops here until the template has been edited.
if(PROJECT_NAME MATCHES "^TEMPLATE_")
    message(FATAL_ERROR "CMakeLists.txt is still a template. Replace every TEMPLATE_ placeholder (see the comments at the top of the file).")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# AddressSanitizer (also reports memory leaks, which checks your new/delete pairs):
#   cmake -S . -B build-asan -DENABLE_ASAN=ON
#   cmake --build build-asan
#   ./build-asan/otari_roster
option(ENABLE_ASAN "Build with AddressSanitizer" OFF)

add_compile_options(-Wall -Wextra)
if(ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address)
endif()

add_library(otari_lib STATIC
    src/combatant.cpp
    src/hero.cpp
    src/monster.cpp
    src/roster.cpp
)
target_include_directories(otari_lib PUBLIC include)

add_executable(otari_roster app/main.cpp)
target_link_libraries(otari_roster PRIVATE otari_lib)

# Catches a partly edited template (for example, only the project name was changed).
if(TARGET TEMPLATE_LIB OR TARGET TEMPLATE_EXE)
    message(FATAL_ERROR "TEMPLATE_LIB and TEMPLATE_EXE are placeholders. Replace them with your own target names.")
endif()
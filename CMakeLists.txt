#
# Name: Ibrahim Salman
# Project: Sky Drop Collector
# File: CMakeLists.txt
#

cmake_minimum_required(VERSION 3.16)

project(SkyDropCollector LANGUAGES CXX)

# Use C++17 for a simple modern C++ setup.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The game only needs the basic SFML modules for drawing, input, and timing.
include(FetchContent)
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

# If SFML is not installed already, CMake grabs a copy during setup.
if (NOT SFML_FOUND)
    FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.2
    )
    FetchContent_MakeAvailable(SFML)
endif()

add_executable(SkyDropCollector
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Box.cpp
)

target_include_directories(SkyDropCollector PRIVATE include)
target_link_libraries(SkyDropCollector PRIVATE sfml-graphics sfml-window sfml-system)

# On Windows, keep the SFML DLLs beside the executable so the game can run
# directly from the build or release folder.
if (WIN32 AND TARGET sfml-graphics)
    add_custom_command(TARGET SkyDropCollector POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE_DIR:SkyDropCollector>
    )
endif()

# Extra warnings helped catch small mistakes while working on the project.
if (MSVC)
    target_compile_options(SkyDropCollector PRIVATE /W4)
else()
    target_compile_options(SkyDropCollector PRIVATE -Wall -Wextra -pedantic)
endif()

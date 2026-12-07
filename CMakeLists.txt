cmake_minimum_required(VERSION 3.28)

project(phymath_sandbox
        VERSION 0.2.0
        DESCRIPTION "Physics, Math, Algo Simulation."
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_EXTENSIONS        OFF) # -std=c++23, а не -std=gnu++23

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

set(PHYMATH_APP_SOURCES
        src/main.cc
        src/app/Application.cc
        src/app/Application.h
        src/world/World.cc
        src/world/World.h
        src/physics/CircleBody.cc
        src/physics/CircleBody.h
        src/ui/TextField.cc
        src/ui/TextField.h
)

add_executable(phymath_sandbox
        ${PHYMATH_APP_SOURCES}
)

add_executable(probe
        probe/probe.cpp)

add_custom_command(TARGET phymath_sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:phymath_sandbox>/assets)

#target_include_directories(phymath_sandbox PRIVATE src)
target_link_libraries(phymath_sandbox
        PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::System
)
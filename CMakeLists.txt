cmake_minimum_required(VERSION 3.28)

project(phymath_sandbox
        VERSION 0.2.0
        DESCRIPTION "Physics, Math, Algo Simulation."
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD          20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF) # -std=c++23, а не -std=gnu++23

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

set(PHYMATH_APP_SOURCES
        src/main.cc
        src/core/Engine.cc
        src/core/Engine.h
        src/core/World.cc
        src/core/World.h
        src/entity/CircleBody.cc
        src/entity/CircleBody.h
        src/entity/TextField.cc
        src/entity/TextField.h
        src/entity/LineBody.cc
        src/entity/LineBody.h
        src/entity/Cannon.cc
        src/entity/Cannon.h
)

add_executable(phymath_sandbox
        ${PHYMATH_APP_SOURCES}
)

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
cmake_minimum_required(VERSION 3.21)
project(arkanoid LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


find_package(SFML 3 COMPONENTS Graphics Window System QUIET)

if(NOT SFML_FOUND)
    message(STATUS "Installed SFML 3 not found, downloading SFML 3.1.0...")
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF)           
    set(SFML_BUILD_AUDIO   OFF)          
    set(SFML_BUILD_NETWORK OFF)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.1.0
        GIT_SHALLOW    ON
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()


add_executable(arkanoid
    game/main.cpp
    game/game.cpp
    game/world.cpp
    game/menu.cpp
    object/gamestate.cpp
    object/player.cpp
    object/window.cpp
    object/ball.cpp
    object/paddle.cpp
    object/brick.cpp)

target_include_directories(arkanoid PRIVATE include)



target_link_libraries(arkanoid PRIVATE
    SFML::Graphics SFML::Window SFML::System)

add_custom_command(TARGET arkanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:arkanoid>/assets)
            
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(arkanoid PRIVATE -Wall -Wextra)
endif()


add_custom_command(TARGET arkanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:arkanoid> $<TARGET_FILE_DIR:arkanoid>
    COMMAND_EXPAND_LISTS)
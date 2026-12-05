cmake_minimum_required(VERSION 3.21)
project(arkanoid LANGUAGES CXX)

# SFML 3 needs C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- SFML: use an installed copy if found, otherwise download 3.1.0 ----
find_package(SFML 3 COMPONENTS Graphics Window System QUIET)

if(NOT SFML_FOUND)
    message(STATUS "Installed SFML 3 not found, downloading SFML 3.1.0...")
    include(FetchContent)
    set(BUILD_SHARED_LIBS OFF)           # link SFML statically: no DLLs needed
    set(SFML_BUILD_AUDIO   OFF)          # we only use graphics/window/system
    set(SFML_BUILD_NETWORK OFF)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        3.1.0
        GIT_SHALLOW    ON
        SYSTEM)
    FetchContent_MakeAvailable(SFML)
endif()

# ---- the game ----
add_executable(arkanoid
    game.cpp
    ball.cpp
    paddle.cpp
    brick.cpp)

target_link_libraries(arkanoid PRIVATE
    SFML::Graphics SFML::Window SFML::System)

# warnings (would have caught the "control reaches end of non-void function")
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(arkanoid PRIVATE -Wall -Wextra)
endif()

# if SFML is a shared (DLL) build, copy its DLLs next to the .exe
add_custom_command(TARGET arkanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:arkanoid> $<TARGET_FILE_DIR:arkanoid>
    COMMAND_EXPAND_LISTS)
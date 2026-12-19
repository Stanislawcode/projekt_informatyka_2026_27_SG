cmake_minimum_required(VERSION 3.20)
project(Arkanoid LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


include(FetchContent)
set(FETCHCONTENT_QUIET OFF)



# SFML - GRAPHICS
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.1.0
)
set(BUILD_SHARED_LIBS OFF)      # link SFML statically, so no .dll files are needed next to the .exe
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_MakeAvailable(SFML)



# CATCH2 - TESTING
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.0
)
FetchContent_MakeAvailable(Catch2)



# ACTUAL THINGS TO COMPILE
# everything except main.cpp lives in a library,
# so the game and the tests use the same code
set(GAME_CORE_SOURCES
    game/game.cpp
    game/menu.cpp
    game/world.cpp
    object/ball.cpp
    object/brick.cpp
    object/paddle.cpp
    object/window.cpp
    object/player.cpp
    object/gamestate.cpp
)

add_library(GameCore ${GAME_CORE_SOURCES})
target_include_directories(GameCore PUBLIC include)
target_link_libraries(GameCore PUBLIC SFML::Graphics)

add_executable(Arkanoid
    game/main.cpp
    )
target_link_libraries(Arkanoid PUBLIC GameCore SFML::Graphics)


# UNIT TESTS
enable_testing()
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(tests
    tests/test_ball.cpp
    tests/test_brick.cpp
    tests/test_paddle.cpp
    tests/test_player.cpp
    tests/test_window.cpp
    tests/test_gamestate.cpp
    tests/test_world.cpp
    )

target_link_libraries(tests PUBLIC Catch2::Catch2WithMain GameCore)

catch_discover_tests(tests ADD_TAGS_AS_LABELS WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR})

# copying ./assets folder to Arkanoid executable directory to avoid filepath errs
add_custom_command(TARGET Arkanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:Arkanoid>/assets)

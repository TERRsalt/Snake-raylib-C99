cmake_minimum_required(VERSION 3.13...3.31)
project(Snake-raylib-C99 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME} source/main.c
    source/apple.c

    source/clock.c

    source/display.c

    source/game.c
    source/gameOver.c

    source/mainMenu.c

    source/pause.c
    source/points.c

    source/snakeBody.c

    source/textInTheMiddle.c
)

set(RAYLIB_DIR ${CMAKE_SOURCE_DIR}/vendor/raylib-6.2_linux_amd64)
target_include_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_DIR}/include)
target_link_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_DIR}/lib)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
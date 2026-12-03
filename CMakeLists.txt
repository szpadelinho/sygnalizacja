cmake_minimum_required(VERSION 4.3)
project(sygnalizacja C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(PDCURSES_DIR
        "${CMAKE_SOURCE_DIR}/external/PDCurses"
)

add_executable(sygnalizacja main.c
        headers/types.h
        headers/helpers.h
        modules/helpers.c
        modules/queue.c
        headers/queue.h
        modules/file_operations.c
        headers/file_operations.h
        modules/car.c
        headers/car.h
        modules/traffic_lights.c
        headers/traffic_lights.h
        modules/entry.c
        headers/entry.h
        modules/intersection.c
        headers/intersection.h
        modules/simulation.c
        headers/simulation.h
        modules/commands.c
        headers/commands.h
        modules/render.c
        headers/render.h
)

target_include_directories(sygnalizacja PRIVATE
        "${PDCURSES_DIR}"
)

target_link_libraries(sygnalizacja PRIVATE
        "${PDCURSES_DIR}/wincon/pdcurses.a"
)
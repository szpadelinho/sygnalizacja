cmake_minimum_required(VERSION 4.3)
project(sygnalizacja C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(PDCURSES_DIR
        "${CMAKE_SOURCE_DIR}/external/PDCurses"
)

add_executable(sygnalizacja main.c
        types.h
        helpers.h
        helpers.c
        queue.c
        queue.h
        file_operations.c
        file_operations.h
        car.c
        car.h
        traffic_lights.c
        traffic_lights.h
        entry.c
        entry.h
        intersection.c
        intersection.h
        simulation.c
        simulation.h
        commands.c
        commands.h
        render.c
        render.h
)

target_include_directories(sygnalizacja PRIVATE
        "${PDCURSES_DIR}"
)

target_link_libraries(sygnalizacja PRIVATE
        "${PDCURSES_DIR}/wincon/pdcurses.a"
)
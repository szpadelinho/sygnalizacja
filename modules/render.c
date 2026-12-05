#include "../headers/render.h"
#include <curses.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/intersection.h"

void initRenderer() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    start_color();

    init_pair(20, COLOR_BLACK, COLOR_WHITE); //black on white
    init_pair(1, COLOR_WHITE, COLOR_BLACK); //white on black

    init_pair(2, COLOR_RED, COLOR_BLACK); // red
    init_pair(3, COLOR_YELLOW, COLOR_BLACK); //yellow
    init_pair(4, COLOR_GREEN, COLOR_BLACK); //green

    init_pair(5, 42, COLOR_BLACK); //mint
    init_pair(6, 88, COLOR_BLACK); //maroon
    init_pair(7, 57, COLOR_BLACK); //sea blue
    init_pair(8, 76, COLOR_BLACK); //lime

    init_pair(9, 12, COLOR_BLACK); //dark mint
    init_pair(10, 74, COLOR_BLACK); //violet
    init_pair(11, 90, COLOR_BLACK); //deep purple
    init_pair(12, 99, COLOR_BLACK); //ocean blue
    init_pair(13, 41, COLOR_BLACK); //red sand
}

void closeRenderer() {
    endwin();
}

void renderStatsForEntry(Entry *entry, int y, int x, const char* str, int color) {
    renderText(y, x, color, str, 0, 0);
    renderText(y + 1, x, 13, "In queue: %d", entry->stats.inQueue, 0);
    renderText(y + 2, x, 12, "Passing: %d", entry->stats.passing, 0);
    renderText(y + 3, x, 11, "Completed: %d", entry->stats.completed, 0);
    renderText(y + 4, x, 10, "Avg await: %d", entry->stats.avgWait, 0);
    renderText(y + 5, x, 9, "Avg cross: %d", entry->stats.avgCross, 0);
}

void renderDirectionSymbols(int offsetX, int offsetY) {
    renderText(offsetY, CENTER_X + offsetX, 5, "N", 0, 0);
    renderText(CENTER_Y + offsetY, offsetX, 6, "W", 0, 0);
    renderText(BOARD_HEIGHT - 1  + offsetY, CENTER_X + offsetX, 7, "S", 0, 0);
    renderText(CENTER_Y + offsetY, BOARD_WIDTH - 1 + offsetX, 8, "E", 0, 0);
}

TrafficLight findTrafficLightsLocation(Intersection *intersection, int y, int x) {
    if (x == CENTER_X && y == ROAD_BORDER_H_TOP) {
        return intersection->lights[0];
    }
    if (x == CENTER_X && y == ROAD_BORDER_H_BOTTOM) {
        return intersection->lights[1];
    }
    if (x == ROAD_BORDER_V_LEFT && y == CENTER_Y) {
        return intersection->lights[2];
    }
    if (x == ROAD_BORDER_V_RIGHT && y == CENTER_Y) {
        return intersection->lights[3];
    }
    fprintf(stderr, "ERROR: Cannot locate the TrafficLight object");
    exit(EXIT_FAILURE);
}

void setTrafficLightsCoordinates(int *x, int *y, Direction location) {;
    switch (location) {
        case NORTH:
            *x = CENTER_X;
            *y = ROAD_BORDER_H_TOP;
            break;
        case SOUTH:
            *x = CENTER_X;
            *y = ROAD_BORDER_H_BOTTOM;
            break;
        case WEST:
            *x = ROAD_BORDER_V_LEFT;
            *y = CENTER_Y;
            break;
        case EAST:
            *x = ROAD_BORDER_V_RIGHT;
            *y = CENTER_Y;
            break;
        default:
            *x = 0;
            *y = 0;
    }
}

void setTrafficLightsValues(char *c, int *color, Lights value) {
    switch (value) {
        case RED:
            *color = 2;
            *c = 'X';
            break;
        case YELLOW:
            *color = 3;
            *c = 'V';
            break;
        case GREEN:
            *color = 4;
            *c = 'O';
            break;
    }
}

void renderTrafficLights(int offsetX, int offsetY, TrafficLight *lights) {
    int x, y;
    int color;
    char c;

    setTrafficLightsCoordinates(&x, &y, lights->location);
    setTrafficLightsValues(&c, &color, lights->color);

    attron(COLOR_PAIR(color));
    mvaddch(y + offsetY, x + offsetX, c);
    attroff(COLOR_PAIR(color));
}

void renderText(int y, int x, int color, const char *text, int valueA, int valueB) {
    attron(COLOR_PAIR(color));
    mvprintw(y, x, text, valueA, valueB);
    attroff(COLOR_PAIR(color));
}

void renderCar(Car *car, int offsetX, int offsetY) {
    char model;

    switch (car->direction) {
        case NORTH:
            model = '^';
            break;
        case EAST:
            model = '>';
            break;
        case SOUTH:
            model = 'v';
            break;
        case WEST:
            model = '<';
            break;
        default:
            model = '?';
    }

    attron(COLOR_PAIR(20));
    mvaddch(car->position.y + offsetY, car->position.x + offsetX, model);
    attroff(COLOR_PAIR(20));
}

void drawIntersection(Intersection *intersection, int offsetX, int offsetY) {
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            bool isVertical = (x >= ROAD_BORDER_V_LEFT && x <= ROAD_BORDER_V_RIGHT);
            bool isHorizontal = (y >= ROAD_BORDER_H_TOP && y <= ROAD_BORDER_H_BOTTOM);
            bool isIntersection = isVertical && isHorizontal;

            char ch = ' ';

            if ((x == ROAD_BORDER_V_LEFT || x == ROAD_BORDER_V_RIGHT) && (y == ROAD_BORDER_H_TOP || y == ROAD_BORDER_H_BOTTOM)) {
                ch = '+';
            }
            else if ((x == ROAD_BORDER_V_LEFT || x == ROAD_BORDER_V_RIGHT) && !isIntersection) {
                ch = '|';
            }
            else if ((y == ROAD_BORDER_H_TOP || y == ROAD_BORDER_H_BOTTOM) && !isIntersection) {
                ch = '-';
            }
            else if (x == CENTER_X && !isIntersection) {
                ch = (y % 2 == 0) ? '|' : ' ';
            }
            else if (y == CENTER_Y && !isIntersection) {
                ch = (x % 2 == 0) ? '-' : ' ';
            }
            else if (isVertical || isHorizontal) {
                ch = '.';
            }

            mvaddch(y + offsetY, x + offsetX, ch);
        }
    }
}

void drawInitPanel(Intersection *intersection) {
    renderText(0, 0, 10, "================================", 0, 0);
    renderText(1, 0, 10, "SYSTEM INFORMATION", 0, 0);
    renderText(2, 0, 10, "--------------------------------", 0, 0);
    renderText(3, 0, 4, "SIMULATION MODE: %d", intersection->options.simulationMode, 0);
    renderText(4, 0, 3, "LOAD DATA TYPE: %d", intersection->options.loadType, 0);
    renderText(5, 0, 12, "INTERSECTION MODE: %d", intersection->options.intersectionMode, 0);
    renderText(6, 0, 10, "--------------------------------", 0, 0);
    renderText(7, 0, 5, "BOARD DIMENSIONS: %dx%d", BOARD_WIDTH, BOARD_HEIGHT);
    renderText(8, 0, 11, "SIMULATION STEPS: %d", MAX_STEPS, 0);
    renderText(9, 0, 7, "CAR QUEUE SIZE LIMIT: %d", MAX_CARS_IN_QUEUE, 0);
    renderText(10, 0, 10, "================================", 0, 0);
    renderText(12, 0, 20, "RUN (R) | LOAD (L) | OPTIONS (O) | EXIT (X)", 0, 0);
}

void drawSettingsPanel(Intersection *intersection) {
    drawInitPanel(intersection);
    renderText(12, 0, 20, "AUTO (A) | MANUAL (M) | DATAFILE (D) | RANDOM (R) | CONSOLE (C) | NORMAL (N) | CLOCK (K) | BACK (X)", 0, 0);
}

void drawBoard(Intersection *intersection) {
    int offsetX = 0, offsetY = 2;

    clear();

    drawIntersection(intersection, offsetX, offsetY);

    renderDirectionSymbols(offsetX, offsetY);

    attron(COLOR_PAIR(8));
    mvprintw(0, CENTER_X - strlen("CURRENT STEP: %d (%d)") / 2, "CURRENT STEP: %d (%d)", intersection->currentStep, intersection->totalStep);
    attroff(COLOR_PAIR(8));

    attron(COLOR_PAIR(20));
    if (intersection->options.simulationMode == AUTO && !intersection->options.isPaused) {
        renderText(BOARD_HEIGHT + 1 + offsetY, 0, 20, "PAUSE (P) | MANUAL (M) | SAVE (S) | EXIT (X)", 0, 0);
    }
    if (intersection->options.simulationMode == AUTO && intersection->options.isPaused) {
        renderText(BOARD_HEIGHT + 1 + offsetY, 0, 20, "PAUSE (P) | SAVE (S) | EXIT (X)", 0, 0);
    }
    if (intersection->options.simulationMode == MANUAL) {
        renderText(BOARD_HEIGHT + 1 + offsetY, 0, 20, "NEXT (N) | AUTO (A) | SAVE (S) | EXIT (X)", 0, 0);
    }
    attroff(COLOR_PAIR(20));

    renderStatsForEntry(&intersection->entries[0], offsetY, offsetX, "NORTH ENTRY", 5);
    renderStatsForEntry(&intersection->entries[3], BOARD_HEIGHT - 1 - 5 + offsetY, 0 + offsetX, "WEST ENTRY", 6);
    renderStatsForEntry(&intersection->entries[2], BOARD_HEIGHT - 1 - 5 + offsetY, BOARD_WIDTH - strlen("SOUTH ENTRY") + offsetX, "SOUTH ENTRY", 7);
    renderStatsForEntry(&intersection->entries[1], offsetY, BOARD_WIDTH - strlen("EAST ENTRY") + offsetX, "EAST ENTRY", 8);

    for (int i = 0; i < 4; i++) {
        renderTrafficLights(offsetX, offsetY, &intersection->lights[i]);
    }

    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;

        for (int j = 0; j < queue->size; j++) {
            renderCar(&queue->cars[j], offsetX, offsetY);
        }
    }

    for (int i = 0; i < intersection->carsOnIntersectionCount; i++) {
        renderCar(&intersection->carsOnIntersection[i], offsetX, offsetY);
    }

    refresh();
}
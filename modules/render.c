#include "../headers/render.h"
#include <curses.h>
#include <string.h>
#include "../headers/intersection.h"

void initRenderer() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);
    init_pair(4, COLOR_GREEN, COLOR_BLACK);

    init_pair(5, 42, COLOR_BLACK);
    init_pair(6, 88, COLOR_BLACK);
    init_pair(7, 57, COLOR_BLACK);
    init_pair(8, 76, COLOR_BLACK);


    init_pair(9, 12, COLOR_BLACK);
    init_pair(10, 74, COLOR_BLACK);
    init_pair(11, 90, COLOR_BLACK);
    init_pair(12, 99, COLOR_BLACK);
    init_pair(13, 41, COLOR_BLACK);
}

void closeRenderer() {
    endwin();
}

void renderStatsForEntry(int y, int x, const char* str, int color) {
    attron(COLOR_PAIR(color));
    mvaddstr(y, x, str);
    attroff(COLOR_PAIR(color));

    attron(COLOR_PAIR(13));
    mvaddstr(y + 1, x, "In queue: 0");
    attroff(COLOR_PAIR(13));

    attron(COLOR_PAIR(12));
    mvaddstr(y + 2, x, "Passed: 0");
    attroff(COLOR_PAIR(12));

    attron(COLOR_PAIR(11));
    mvaddstr(y + 3, x, "Went in: 0");
    attroff(COLOR_PAIR(11));

    attron(COLOR_PAIR(10));
    mvaddstr(y + 4, x, "Avg await: 0");
    attroff(COLOR_PAIR(10));

    attron(COLOR_PAIR(9));
    mvaddstr(y + 5, x, "Avg cross: 0");
    attroff(COLOR_PAIR(9));
}

void renderDirectionSymbols(int y, int x, char c, int color) {
    attron(COLOR_PAIR(color));
    mvaddch(y, x, c);
    attroff(COLOR_PAIR(color));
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

void drawBoard(Intersection *intersection) {
    int offsetX = 0, offsetY = 2;

    clear();

    drawIntersection(intersection, offsetX, offsetY);

    renderDirectionSymbols(offsetY, CENTER_X + offsetX, 'N', 5);
    renderDirectionSymbols(CENTER_Y + offsetY, offsetX, 'W', 6);
    renderDirectionSymbols(BOARD_HEIGHT - 1  + offsetY, CENTER_X + offsetX, 'S', 7);
    renderDirectionSymbols(CENTER_Y + offsetY, BOARD_WIDTH - 1 + offsetX, 'E', 8);

    attron(COLOR_PAIR(8));
    mvprintw(0, CENTER_X - strlen("CURRENT"), "CURRENT STEP: %d (%d)", intersection->currentStep, intersection->totalStep);
    attroff(COLOR_PAIR(8));

    renderStatsForEntry(offsetY, offsetX, "NORTH ENTRY", 5);
    renderStatsForEntry(BOARD_HEIGHT - 1 - 5 + offsetY, 0 + offsetX, "WEST ENTRY", 6);
    renderStatsForEntry(BOARD_HEIGHT - 1 - 5 + offsetY, BOARD_WIDTH - strlen("SOUTH ENTRY") + offsetX, "SOUTH ENTRY", 7);
    renderStatsForEntry(offsetY, BOARD_WIDTH - strlen("EAST ENTRY") + offsetX, "EAST ENTRY", 8);

    for (int i = 0; i < 4; i++) {
        renderTrafficLights(offsetX, offsetY, &intersection->lights[i]);
    }

    refresh();
}
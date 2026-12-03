#include "render.h"
#include <curses.h>

void initRenderer() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
    init_pair(4, COLOR_YELLOW, COLOR_BLACK);
    init_pair(5, COLOR_CYAN, COLOR_BLACK);
    init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(7, COLOR_BLUE, COLOR_BLACK);
}

void closeRenderer() {
    endwin();
}

void drawBoard() {
    clear();

    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            bool isVertical = (x >= ROAD_BORDER_V_LEFT && x <= ROAD_BORDER_V_RIGHT);
            bool isHorizontal = (y >= ROAD_BORDER_H_TOP && y <= ROAD_BORDER_H_BOTTOM);
            bool isIntersection = isVertical && isHorizontal;

            char ch = ' ';

            if ((x == ROAD_BORDER_V_LEFT || x == ROAD_BORDER_V_RIGHT) && (y == ROAD_BORDER_H_TOP || y == ROAD_BORDER_H_BOTTOM)) {
                ch = '+';
            }
            else if (isIntersection && ((x == CENTER_X && (y == ROAD_BORDER_H_TOP || y == ROAD_BORDER_H_BOTTOM)) ||(y == CENTER_Y && (x == ROAD_BORDER_V_LEFT || x == ROAD_BORDER_V_RIGHT)))) {
                attron(COLOR_PAIR(2));
                ch = 'X';
                mvaddch(y, x, ch);
                attroff(COLOR_PAIR(2));
                continue;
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

            mvaddch(y, x, ch);
        }
    }

    attron(COLOR_PAIR(7));
    mvaddch(0, CENTER_X, 'N');
    attroff(COLOR_PAIR(7));

    attron(COLOR_PAIR(2));
    mvaddch(BOARD_HEIGHT - 1, CENTER_X, 'W');
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(5));
    mvaddch(CENTER_Y, 0, 'S');
    attroff(COLOR_PAIR(5));

    attron(COLOR_PAIR(6));
    mvaddch(CENTER_Y, BOARD_WIDTH - 1, 'E');
    attroff(COLOR_PAIR(6));

    refresh();
}
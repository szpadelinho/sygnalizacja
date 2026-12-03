#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "commands.h"
#include "curses.h"
#include "types.h"
#include "intersection.h"
#include "render.h"

int main(void) {
    srand(time(NULL));
    Intersection intersection = initIntersection();
    //while (executeCommand(&intersection));
    initRenderer();
    drawBoard();
    getch();
    closeRenderer();
    return 0;
}

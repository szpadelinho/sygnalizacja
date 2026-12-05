#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "curses.h"
#include "headers/commands.h"
#include "headers/types.h"
#include "headers/intersection.h"
#include "headers/render.h"

int main(void) {
    srand(time(NULL));
    Intersection intersection = initIntersection();
    initRenderer();
    while (executeCommand(&intersection));
    closeRenderer();
    return 0;
}

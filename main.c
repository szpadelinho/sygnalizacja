#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "curses.h"
#include "headers/car.h"
#include "headers/commands.h"
#include "headers/types.h"
#include "headers/intersection.h"
#include "headers/render.h"
#include "headers/simulation.h"

int main(void) {
    srand(time(NULL));
    Intersection intersection = initIntersection();
    Car cars[] = {
        initCar(0, NORTH, NULL),
        initCar(3, WEST, NULL),
        initCar(5, SOUTH, NULL),
        initCar(8, EAST, NULL)
    };

    initRenderer();
    //while (executeCommand(&intersection));
    allocateCars(&intersection, cars, 4);
    runSimulation(&intersection);
    closeRenderer();
    return 0;
}

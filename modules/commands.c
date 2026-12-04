#include "../headers/commands.h"
#include "../headers/car.h"
#include "../headers/render.h"
#include "../headers/queue.h"
#include "../headers/simulation.h"

#include <stdio.h>
#include <stdlib.h>

int executeCommand(Intersection *intersection) {
    char c;
    drawInitPanel(intersection);
    scanf(" %c", &c);
    switch (c) {
        case 'X': case 'x':
            return 0;
        case 'C': case 'c': {
            const Car car = initCar(0, NORTH, "TRUCK");
            addToQueue(&intersection->entries[(int)car.direction].queue, car);
            break;
        }
        case 'R': case 'r':
            runSimulation(intersection);
            closeRenderer();
            break;
        default:
            fprintf(stderr, "ERROR: Invalid command.\n");
            break;
    }
    return 1;
}
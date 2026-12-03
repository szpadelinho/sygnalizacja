#include "commands.h"

#include <stdio.h>

#include "car.h"
#include "helpers.h"
#include "queue.h"
#include "simulation.h"

int executeCommand(Intersection *intersection) {
    char c;
    scanf(" %c", &c);
    switch (c) {
        case 'X': case 'x':
            return 0;
        case 'C': case 'c': {
            const Car car = initCar(0, NORTH, "TRUCK");
            addToQueue(&intersection->entries[(int)car.direction].queue, car);
            break;
        }
        case 'S': case 's':
            runSimulation(intersection);
            intersection->currentStep = 0;
            break;
        case 'P': case 'p':
            print(intersection);
            break;
        default:
            fprintf(stderr, "ERROR: Invalid command.");
            break;
    }
    return 1;
}

void print(Intersection *intersection) {
    int step = intersection->currentStep;
    printf("--------------------------------\n");
    printf("STEP %d:\n", step);
    printf("%s (N-S), %s (W-E)\n", getColorName(intersection->lights[0].color), getColorName(intersection->lights[1].color));
}
#include "../headers/commands.h"
#include "../headers/car.h"
#include "../headers/render.h"
#include "../headers/queue.h"
#include "../headers/simulation.h"

#include <stdio.h>

void showInfo() {
    printf("--------------------------------\n");
    printf("SYSTEM INFORMATION:\n");
    printf("--------------------------------\n");
    printf("SIMULATION MODE: AUTO\n");
    printf("LOAD DATA TYPE: FILE\n");
    printf("INTERSECTION MODE: NORMAL\n");
    printf("--------------------------------\n");
}

int executeCommand(Intersection *intersection) {
    char c;
    showInfo();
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
            initRenderer();
            runSimulation(intersection);
            closeRenderer();
            break;
        default:
            fprintf(stderr, "ERROR: Invalid command.");
            break;
    }
    return 1;
}
#include "../headers/simulation.h"
#include "../headers/commands.h"
#include "../headers/intersection.h"
#include "../headers/queue.h"
#include "../headers/traffic_lights.h"
#include "../headers/render.h"
#include "../headers/file_operations.h"

#include "curses.h"
#include <windows.h>
#include <stdio.h>

void runSimulation(Intersection *intersection) {
    if (intersection->totalStep == 0) {
        if (intersection->options.loadType == DATAFILE) {
            loadDataFromFile(intersection);
        }
        else if (intersection->options.loadType == CONSOLE) {
            allocateCars(intersection, intersection->scheduledCars, intersection->scheduledCarsCount);
        }
        else {}
    }
    while (true) {
        int input = handleSimulationInput(intersection);

        if (input == -1) {
            break;
        }

        bool isNextStep = false;

        if (intersection->options.simulationMode == AUTO) {
            isNextStep = !intersection->options.isPaused;
        }
        else if (intersection->options.simulationMode == MANUAL) {
            isNextStep = input == 1;
        }

        if (isNextStep && intersection->scheduledCarsCount != intersection->completedCarsCount) {
            processArrivals(intersection);
        }

        drawBoard(intersection);

        if (isNextStep && intersection->scheduledCarsCount != intersection->completedCarsCount) {
            executeStep(intersection);
        }

        if (intersection->options.simulationMode == AUTO) {
            Sleep(2 * 500); //multiplier x milliseconds
        }

        if (intersection->currentStep >= 60) {
            intersection->currentStep = 0;
        }
    }
}

bool isPositionFree(Intersection *intersection, Position position) {
    if (intersection == NULL) {
        return false;
    }

    //checking in queues
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;
        for (int j = 0; j < queue->size; j++) {
            Car *car = &queue->cars[j];

            if (car->position.x == position.x && car->position.y == position.y) {
                return false;
            }
        }
    }

    //checking in carsOnIntersection
    for (int i = 0; i < intersection->carsOnIntersectionCount; i++) {
        Car *car = &intersection->carsOnIntersection[i];

        if (car->position.x == position.x && car->position.y == position.y) {
            return false;
        }
    }

    return true;
}

void setCarSpawnPosition(Car *car) {
    switch (car->location) {
        case NORTH:
            car->position.x = NS_LANE_X;
            car->position.y = 0;
            break;
        case EAST:
            car->position.x = BOARD_WIDTH - 1;
            car->position.y = EW_LANE_Y;
            break;
        case SOUTH:
            car->position.x = SN_LANE_X;
            car->position.y = BOARD_HEIGHT - 1;
            break;
        case WEST:
            car->position.x = 0;
            car->position.y = WE_LANE_Y;
            break;
        default:
            car->position.x = CENTER_X;
            car->position.y = CENTER_Y;
    }
}

void moveCar(Car *car) {
    if (car == NULL) {
        return;
    }

    car->position = getNextPosition(car);
}

void executeStep(Intersection *intersection) {
    int currentStep = intersection->currentStep;

    if (currentStep < 0 || currentStep >= 60) {
        fprintf(stderr, "ERROR: Current simulation step is out of range.");
        return;
    }

    updateTrafficLights(intersection);
    processIntersection(intersection);
    processQueues(intersection);

    intersection->currentStep++;
    intersection->totalStep++;
}
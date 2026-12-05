#include "../headers/intersection.h"
#include <stdio.h>
#include <stdlib.h>
#include "../headers/entry.h"
#include "../headers/queue.h"
#include "../headers/simulation.h"
#include "../headers/traffic_lights.h"
#include "../headers/render.h"

Intersection initIntersection() {
    Intersection intersection;
    intersection.lights = initTrafficLights();
    if (intersection.lights == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize lights for object Intersection.");
        exit(EXIT_FAILURE);
    }
    intersection.carsOnIntersection = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    intersection.scheduledCars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    intersection.completedCars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    if (intersection.carsOnIntersection == NULL || intersection.completedCars == NULL || intersection.scheduledCars == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize arrays for object Intersection.");
        exit(EXIT_FAILURE);
    }

    intersection.options.intersectionMode = NORMAL;
    intersection.options.loadType = DATAFILE;
    intersection.options.simulationMode = AUTO;
    intersection.options.isPaused = false;

    intersection.carsOnIntersectionCount = 0;
    intersection.nextScheduledCar = 0;
    intersection.scheduledCarsCount = 0;
    intersection.completedCarsCount = 0;

    intersection.entries = initEntries();
    if (intersection.entries == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize entries for object Intersection.");
        exit(EXIT_FAILURE);
    }
    intersection.currentStep = 0;
    intersection.totalStep = 0;

    return intersection;
}

bool isPastIntersection(Car *car) {
    switch (car->direction) {
        case NORTH:
            if (car->position.y < ROAD_BORDER_H_TOP && car->state == PASSING) {
                return true;
            }
            break;
        case SOUTH:
            if (car->position.y > ROAD_BORDER_H_BOTTOM && car->state == PASSING) {
                return true;
            }
            break;
        case EAST:
            if (car->position.x > ROAD_BORDER_V_RIGHT && car->state == PASSING) {
                return true;
            }
            break;
        case WEST:
            if (car->position.x < ROAD_BORDER_V_LEFT && car->state == PASSING) {
                return true;
            }
            break;
    }

    return false;
}

void processIntersection(Intersection *intersection) {
    int i = 0;
    while (i < intersection->carsOnIntersectionCount) {
        Car *car = &intersection->carsOnIntersection[i];

        Position nextPosition = getNextPosition(car);

        bool isOutOfBoard = nextPosition.x < 0 || nextPosition.x >= BOARD_WIDTH || nextPosition.y < 0 || nextPosition.y >= BOARD_HEIGHT;
        if (isOutOfBoard && intersection->completedCarsCount >= MAX_CARS_IN_QUEUE) {
            i++;
            continue;
        }

        if (!isOutOfBoard && !isPositionFree(intersection, nextPosition)) {
            i++;
            continue;
        }

        car->position = nextPosition;

        if (isPastIntersection(car)) {
            car->state = PASSED;
            intersection->entries[car->location].stats.passing--;
        }

        if (isOutOfBoard) {
            car->state = COMPLETED;

            intersection->completedCars[intersection->completedCarsCount++] = *car;
            intersection->entries[car->location].stats.completed++;

            for (int j = i; j < intersection->carsOnIntersectionCount - 1; j++) {
                intersection->carsOnIntersection[j] = intersection->carsOnIntersection[j + 1];
            }
            intersection->carsOnIntersectionCount--;
            continue;
        }

        i++;
    }
}

void processArrivals(Intersection *intersection) {
    while (intersection->nextScheduledCar < intersection->scheduledCarsCount) {
        Car car = intersection->scheduledCars[intersection->nextScheduledCar];

        if (car.arrivalStep > intersection->totalStep) {
            return;
        }

        setCarSpawnPosition(&car);

        if (!isPositionFree(intersection, car.position)) {
            return;
        }

        addToQueue(&intersection->entries[(int)car.location].queue, car);
        intersection->entries[(int)car.location].stats.inQueue++;
        intersection->nextScheduledCar++;
    }
}

void allocateCars(Intersection *intersection, Car *cars, int count) {
    if (intersection == NULL || intersection->scheduledCars == NULL) {
        fprintf(stderr, "ERROR: Intersection is NULL.");
        return;
    }

    for (int i = 0; i < count; i++) {
        intersection->scheduledCars[i] = cars[i];
    }
    intersection->scheduledCarsCount = count;
    intersection->nextScheduledCar = 0;
}
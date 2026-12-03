#include "../headers/intersection.h"
#include <stdio.h>
#include <stdlib.h>
#include "../headers/entry.h"
#include "../headers/queue.h"
#include "../headers/traffic_lights.h"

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

void processIntersection(Intersection *intersection) {
    int i = 0;
    while (i < intersection->carsOnIntersectionCount) {
        Car *car = &intersection->carsOnIntersection[i];
        if (car->state == WAITING) {
            car->state = PASSED;
            i++;
        }
        else if (car->state == PASSED) {
            if (intersection->completedCarsCount >= MAX_CARS_IN_QUEUE) {
                i++;
                continue;
            }
            car->state = PASSED;
            intersection->completedCars[intersection->completedCarsCount++] = *car;
            for (int j = i; j < intersection->carsOnIntersectionCount - 1; j++) {
                intersection->carsOnIntersection[j] = intersection->carsOnIntersection[j + 1];
            }
            intersection->carsOnIntersectionCount--;
        }
        else {
            i++;
        }
    }
}

void processArrivals(Intersection *intersection) {
    while (intersection->nextScheduledCar < intersection->scheduledCarsCount) {
        int i = intersection->nextScheduledCar;

        Car car = intersection->scheduledCars[i];
        if (intersection->currentStep < car.arrivalStep) {
            break;
        }

        int location = (int)car.location;
        addToQueue(&intersection->entries[location].queue, car);
        intersection->nextScheduledCar++;
    }
}

void allocateCars(Intersection *intersection, Car *cars) {
    intersection->scheduledCars = malloc(MAX_CARS_IN_QUEUE * sizeof(Car));

    if (intersection->scheduledCars == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize scheduledCars for object Intersection.");
    }

    for (int i = 0; i < MAX_CARS_IN_QUEUE; i++) {
        intersection->scheduledCars[i] = cars[i];
    }
    intersection->nextScheduledCar = 0;
}
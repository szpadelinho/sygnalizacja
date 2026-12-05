#include <stdio.h>
#include <stdlib.h>
#include "curses.h"

#include "../headers/helpers.h"
#include "../headers/file_operations.h"
#include "../headers/car.h"
#include "../headers/traffic_lights.h"

void loadDataFromFile(Intersection *intersection) {
    if (intersection == NULL) {
        fprintf(stderr, "ERROR: Cannot open scenario file for reading.\n");
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen("../data/data.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: Cannot open scenario file for reading.\n");
        exit(EXIT_FAILURE);
    }

    int arrivalStep;
    char locationText[2];
    char carTypeText[20];

    while (fscanf(file, "%d %1s %19s", &arrivalStep, locationText, carTypeText) == 3) {
        Direction location = getDirectionFromString(locationText);

        if (location == -1 || arrivalStep < 0) {
            fprintf(stderr, "ERROR: Invalid data in file.\n");
            fclose(file);
            exit(EXIT_FAILURE);
        }

        if (arrivalStep < 0) {
            fprintf(stderr, "ERROR: Invalid arrival step.\n");
            exit(EXIT_FAILURE);
        }

        Car car = initCar(arrivalStep, location, carTypeText);
        intersection->scheduledCars[intersection->scheduledCarsCount++] = car;
    }
    intersection->nextScheduledCar = 0;
    fclose(file);
}

void handleSaveCarArray(FILE *file, Car *cars, int count) {
    if (cars == NULL) {
        fprintf(stderr, "ERROR: Queue is NULL.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "%d\n", count);
    for (int j = 0; j < count; j++) {
        Car *car = &cars[j];
        //ID, arrival step, type, x, y, state, location, direction
        fprintf(file, "%d %d %d %d %d %d %d %d\n", car->ID, car->arrivalStep, car->type, car->position.x, car->position.y, car->state, car->location, car->direction);
    }
}

void handleLoadCarArray(FILE *file, Car *cars, int *count) {
    int loadedCount = 0;

    if (fscanf(file, "%d", &loadedCount) != 1) {
        fprintf(stderr, "ERROR: Invalid data in file.\n");
        exit(EXIT_FAILURE);
    }

    if (loadedCount < 0 || loadedCount > MAX_CARS) {
        endwin();
        fprintf(stderr, "ERROR: Invalid amount of data in file.\n");
        exit(EXIT_FAILURE);
    }

    if (cars == NULL) {
        fprintf(stderr, "ERROR: Queue is NULL.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < loadedCount; i++) {
        int type;
        int state;
        int location;
        int direction;

        Car *car = &cars[i];

        if (fscanf(file, "%d %d %d %d %d %d %d %d", &car->ID, &car->arrivalStep, &type, &car->position.x, &car->position.y, &state, &location, &direction) != 8) {
            fprintf(stderr, "ERROR: Invalid amount of data in file.\n");
            exit(EXIT_FAILURE);
        }
        car->type = (CarType)type;
        car->state = (CarStates)state;
        car->location = (Direction)location;
        car->direction = (Direction)direction;
    }
    *count = loadedCount;
}

void saveSimulation(Intersection *intersection) {
    if (intersection == NULL) {
        fprintf(stderr, "ERROR: Intersection is NULL.\n");
        exit(EXIT_FAILURE);
    }
    FILE *file = fopen("../data/save.txt", "w");

    if (file == NULL) {
        fprintf(stderr, "ERROR: Cannot open file for writing.\n");
        return;
    }

    fprintf(file, "%d %d\n", intersection->currentStep, intersection->totalStep);
    fprintf(file, "%d ", intersection->nextScheduledCar);
    handleSaveCarArray(file, intersection->scheduledCars, intersection->scheduledCarsCount);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;
        if (queue == NULL) {
            fprintf(stderr, "ERROR: Queue is NULL.\n");
            exit(EXIT_FAILURE);
        }

        handleSaveCarArray(file, queue->cars, queue->size);
    }
    handleSaveCarArray(file, intersection->carsOnIntersection, intersection->carsOnIntersectionCount);
    handleSaveCarArray(file, intersection->completedCars, intersection->completedCarsCount);

    for (int i = 0; i < MAX_ENTRIES; i++) {
        Stats *stats = &intersection->entries[i].stats;
        fprintf(file, "%d %d %d %d %d\n", stats->inQueue, stats->passing, stats->completed, stats->avgWait, stats->avgCross);
    }

    fclose(file);
}

void loadSimulation(Intersection *intersection) {
    if (intersection == NULL) {
        fprintf(stderr, "ERROR: Intersection is NULL.\n");
    }

    FILE *file = fopen("../data/save.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "ERROR: Cannot open file for reading.\n");
        exit(EXIT_FAILURE);
    }

    if (fscanf(file, "%d %d", &intersection->currentStep, &intersection->totalStep) != 2 || fscanf(file, "%d", &intersection->nextScheduledCar) != 1) {
        fprintf(stderr, "ERROR: Invalid amount of data in file.\n");
        exit(EXIT_FAILURE);
    }

    handleLoadCarArray(file, intersection->scheduledCars, &intersection->scheduledCarsCount);
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;
        if (queue->cars == NULL) {
            fprintf(stderr, "ERROR: Queue is NULL.\n");
            exit(EXIT_FAILURE);
        }

        handleLoadCarArray(file, queue->cars, &queue->size);
    }
    handleLoadCarArray(file, intersection->carsOnIntersection, &intersection->carsOnIntersectionCount);
    handleLoadCarArray(file, intersection->completedCars, &intersection->completedCarsCount);

    for (int i = 0; i < MAX_ENTRIES; i++) {
        Stats *stats = &intersection->entries[i].stats;

        if (fscanf(file, "%d %d %d %d %d", &stats->inQueue, &stats->passing, &stats->completed, &stats->avgWait, &stats->avgCross) != 5) {
            fclose(file);
        }
    }

    updateTrafficLights(intersection);
}
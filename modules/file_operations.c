#include <stdio.h>
#include <stdlib.h>
#include "../headers/helpers.h"
#include "../headers/file_operations.h"
#include "../headers/car.h"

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

void saveDataToFile(Intersection *intersection) {
    FILE *file = fopen("../data/save.txt", "w");
}

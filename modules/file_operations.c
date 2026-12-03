#include <stdio.h>
#include <stdlib.h>
#include "../headers/helpers.h"
#include "../headers/file_operations.h"
#include "../headers/car.h"

void loadDataFromFile(Intersection *intersection) {
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: Cannot open scenario file for reading.\n");
        exit(EXIT_FAILURE);
    }

    int arrivalStep;
    char locationText;
    char carTypeText[20];

    while (fscanf(file, "%d %c %19s", &arrivalStep, &locationText, carTypeText) == 3) {
        Direction location = getDirectionFromString(&locationText);

        Car car = initCar(arrivalStep, location, carTypeText);
    }
}

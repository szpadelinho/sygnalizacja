#ifndef SYGNALIZACJA_HELPERS_H
#define SYGNALIZACJA_HELPERS_H
#include "helpers.h"
#include <string.h>

Direction getDirectionFromString(const char *text) {
    if (strcmp(text, "N") == 0) return NORTH;
    if (strcmp(text, "S") == 0) return SOUTH;
    if (strcmp(text, "W") == 0) return WEST;
    if (strcmp(text, "E") == 0) return EAST;

    return -1;
}

CarType getCarTypeFromString(const char *text) {
    if (strcmp(text, "MILITARY") == 0) return MILITARY;
    if (strcmp(text, "SERVICE") == 0) return SERVICE;
    if (strcmp(text, "MINI_TRUCK") == 0) return MINI_TRUCK;
    if (strcmp(text, "TRUCK") == 0) return TRUCK;
    if (strcmp(text, "SEDAN") == 0) return SEDAN;
    if (strcmp(text, "COUPE") == 0) return COUPE;
    if (strcmp(text, "HATCHBACK") == 0) return HATCHBACK;
    if (strcmp(text, "SUV") == 0) return SUV;
    if (strcmp(text, "VAN") == 0) return VAN;
    if (strcmp(text, "SPORT") == 0) return SPORT;
    if (strcmp(text, "HYPER") == 0) return HYPER;
    if (strcmp(text, "MICRO") == 0) return MICRO;
    if (strcmp(text, "CONVERTIBLE") == 0) return CONVERTIBLE;
    if (strcmp(text, "OFF_ROAD") == 0) return OFF_ROAD;
    if (strcmp(text, "CROSSOVER") == 0) return CROSSOVER;
    if (strcmp(text, "WAGON") == 0) return WAGON;
    if (strcmp(text, "MUSCLE") == 0) return MUSCLE;
    if (strcmp(text, "ROADSTER") == 0) return ROADSTER;
    if (strcmp(text, "MINIVAN") == 0) return MINIVAN;
    if (strcmp(text, "MINIBUS") == 0) return MINIBUS;
    if (strcmp(text, "BUS") == 0) return BUS;
    if (strcmp(text, "TARGA") == 0) return TARGA;

    return CAR_TYPE_COUNTER;
}

const char* getDirectionName(Direction d) {
    static const char* directionNames[] = {
        "NORTH",
        "EAST",
        "SOUTH",
        "WEST",
    };

    if (d < NORTH || d > WEST) return "UNKNOWN";

    return directionNames[d];
}

const char* getColorName(Lights color) {
    static const char* colorNames[] = {
        "RED",
        "YELLOW",
        "GREEN"
    };

    if (color < RED || color > GREEN) return "UNKNOWN";

    return colorNames[color];
}

Direction getCarDirection(Direction direction) {
    return (Direction)((direction + 2) % 4);
}

PrivilegeDeterminator isCarPrivileged(CarType carType) {
    PrivilegeDeterminator determinator;

    if (carType != CAR_TYPE_COUNTER) {
        determinator.carType = carType;
        determinator.isPrivileged = carType >= MILITARY && carType <= SERVICE;

        return determinator;
    }

    determinator.isPrivileged = rand() % 2 == 0;
    if (determinator.isPrivileged) {
        determinator.carType = (CarType)(rand() % 4);
    }
    else {
        determinator.carType = (CarType)(rand() % (CAR_TYPE_COUNTER - 4) + 4);
    }
    return determinator;
}

TrafficPhase getCurrentTrafficPhase(int step) {
    int currentBound = -1;

    currentBound = currentBound + RED_TIME;
    if (step < currentBound) return PHASE_ALL_RED;

    currentBound = currentBound + YELLOW_START_TIME;
    if (step < currentBound) return PHASE_NS_YELLOW_WE_RED;

    currentBound = currentBound + GREEN_TIME;
    if (step < currentBound) return PHASE_NS_GREEN_WE_RED;

    currentBound = currentBound + YELLOW_END_TIME;
    if (step < currentBound) return PHASE_NS_YELLOW_WE_RED;

    currentBound = currentBound + RED_TIME;
    if (step < currentBound) return PHASE_ALL_RED;

    currentBound = currentBound + YELLOW_START_TIME;
    if (step < currentBound) return PHASE_NS_RED_WE_YELLOW;

    currentBound = currentBound + GREEN_TIME;
    if (step < currentBound) return PHASE_NS_RED_WE_GREEN;

    currentBound = currentBound + YELLOW_END_TIME;
    if (step < currentBound) return PHASE_NS_RED_WE_YELLOW;

    return PHASE_ALL_RED;
}

#endif //SYGNALIZACJA_HELPERS_H

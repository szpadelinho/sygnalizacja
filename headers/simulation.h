#ifndef SYGNALIZACJA_SIMULATION_H
#define SYGNALIZACJA_SIMULATION_H
#include "types.h"

Intersection runSimulation(Intersection *intersection);
static void executeStep(Intersection *intersection);
void setCarSpawnPosition(Car *car);
void moveCar(Car *car);
bool isPositionFree(Intersection *intersection, Position position);

#endif //SYGNALIZACJA_SIMULATION_H

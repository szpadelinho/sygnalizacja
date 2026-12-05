#ifndef SYGNALIZACJA_COMMANDS_H
#define SYGNALIZACJA_COMMANDS_H
#include "types.h"

int executeCommand(Intersection *intersection);
void print(Intersection *intersection);
void handleIntersectionSettings(Intersection *intersection);

int handleSimulationInput(Intersection *intersection);

#endif //SYGNALIZACJA_COMMANDS_H

#ifndef SYGNALIZACJA_HELPERS_H
#define SYGNALIZACJA_HELPERS_H
#include "types.h"

Direction getDirectionFromString(const char *text);
CarType getCarTypeFromString(const char *text);

const char* getDirectionName(Direction d);
const char* getColorName(Lights color);
Direction getCarDirection(Direction direction);

PrivilegeDeterminator isCarPrivileged(CarType carType);

TrafficPhase getCurrentTrafficPhase(int step);

#endif //SYGNALIZACJA_HELPERS_H

#ifndef SYGNALIZACJA_INTERSECTION_H
#define SYGNALIZACJA_INTERSECTION_H
#include "types.h"

Intersection initIntersection();
void processIntersection(Intersection *intersection);
void processArrivals(Intersection *intersection);
void allocateCars(Intersection *intersection, Car *cars);

#endif //SYGNALIZACJA_INTERSECTION_H

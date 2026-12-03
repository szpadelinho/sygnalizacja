#ifndef SYGNALIZACJA_TRAFFIC_LIGHTS_H
#define SYGNALIZACJA_TRAFFIC_LIGHTS_H
#include "types.h"

TrafficLight* initTrafficLights();
void setTrafficLights(Intersection *intersection, Lights NSColor, Lights WEColor);
void updateTrafficLights(Intersection *intersection);

#endif //SYGNALIZACJA_TRAFFIC_LIGHTS_H

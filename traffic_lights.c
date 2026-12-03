#include "traffic_lights.h"
#include <stdio.h>
#include <stdlib.h>
#include "helpers.h"

TrafficLight* initTrafficLights() {
    TrafficLight* lights = malloc(sizeof(TrafficLight) * MAX_TRAFFIC_LIGHTS);
    if (lights == NULL) return NULL;
    for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
        switch (i) {
            case NORTH:
                lights[i].location = NORTH;
                lights[i].direction = SOUTH;
                break;
            case EAST:
                lights[i].location = EAST;
                lights[i].direction = WEST;
                break;
            case SOUTH:
                lights[i].location = SOUTH;
                lights[i].direction = NORTH;
                break;
            case WEST:
                lights[i].location = WEST;
                lights[i].direction = EAST;
                break;
            default:
                fprintf(stderr, "ERROR: Cannot set TrafficLights attributes.");
                return NULL;
        }
        lights[i].color = RED;
    }
    return lights;
}

void setTrafficLights(Intersection *intersection, Lights NSColor, Lights WEColor) {
    for (int i = 0; i < MAX_TRAFFIC_LIGHTS; i++) {
        if (intersection->lights[i].location == NORTH || intersection->lights[i].location == SOUTH) {
            intersection->lights[i].color = NSColor;
        }
        else {
            intersection->lights[i].color = WEColor;
        }
    }
}

void updateTrafficLights(Intersection *intersection) {
    int step = intersection->currentStep;
    TrafficPhase phase = getCurrentTrafficPhase(step);
    //getCurrentTrafficPhase(phase);
    switch (phase) {
        case PHASE_ALL_RED:
            setTrafficLights(intersection, RED, RED);
            break;
        case PHASE_NS_YELLOW_WE_RED:
            setTrafficLights(intersection, YELLOW, RED);
            break;
        case PHASE_NS_GREEN_WE_RED:
            setTrafficLights(intersection, GREEN, RED);
            break;
        case PHASE_NS_RED_WE_YELLOW:
            setTrafficLights(intersection, RED, YELLOW);
            break;
        case PHASE_NS_RED_WE_GREEN:
            setTrafficLights(intersection, RED, GREEN);
            break;
        default:
            fprintf(stderr, "ERROR: Invalid traffic phase.");
            setTrafficLights(intersection, RED, RED);
            break;
    }
}
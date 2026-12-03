#include "simulation.h"

#include <stdio.h>

#include "commands.h"
#include "intersection.h"
#include "queue.h"
#include "traffic_lights.h"

Intersection runSimulation(Intersection *intersection) {
    while (intersection->currentStep < 60) {
        print(intersection);
        executeStep(intersection);
    }
}

static void executeStep(Intersection *intersection) {
    int currentStep = intersection->currentStep;

    if (currentStep < 0 || currentStep >= 60) {
        fprintf(stderr, "ERROR: Current simulation step is out of range.");
        return;
    }

    updateTrafficLights(intersection);
    processIntersection(intersection);
    processArrivals(intersection);
    processQueues(intersection);

    intersection->currentStep++;
}
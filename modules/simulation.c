#include "../headers/simulation.h"
#include "../headers/commands.h"
#include "../headers/intersection.h"
#include "../headers/queue.h"
#include "../headers/traffic_lights.h"
#include "../headers/render.h"
#include "curses.h"
#include<unistd.h>

#include <stdio.h>

Intersection runSimulation(Intersection *intersection) {
    while (true) {
        drawBoard(intersection);
        executeStep(intersection);
        sleep(1);

        if (intersection->currentStep >= 60) {
            intersection->currentStep = 0;
        }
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
    intersection->totalStep++;
}
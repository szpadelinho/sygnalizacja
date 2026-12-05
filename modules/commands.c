#include "../headers/commands.h"
#include "../headers/car.h"
#include "../headers/render.h"
#include "../headers/file_operations.h"
#include "../headers/simulation.h"
#include "../headers/intersection.h"

#include <stdio.h>
#include <stdlib.h>
#include "curses.h"

void handleIntersectionSettings(Intersection *intersection) {
    int key;

    while (true) {
        drawSettingsPanel(intersection);

        key = getch();

        switch (key) {
            case 'A': case 'a':
                intersection->options.simulationMode = AUTO;
                break;
            case 'M': case 'm':
                intersection->options.simulationMode = MANUAL;
                break;
            case 'D': case 'd':
                intersection->options.loadType = DATAFILE;
                break;
            case 'C': case 'c':
                intersection->options.loadType = CONSOLE;
                break;
            case 'N': case 'n':
                intersection->options.intersectionMode = NORMAL;
                break;
            case 'K': case 'k':
                intersection->options.intersectionMode = CLOCK;
                break;
            case 'X': case 'x':
                return;
            default:
                break;
        }
    }
}

int handleSimulationInput(Intersection *intersection) {
    int key = getch();

    switch (key) {
        case 'P': case 'p': {
            intersection->options.isPaused = !intersection->options.isPaused;
            break;
        }
        case 'A': case 'a': {
            intersection->options.simulationMode = AUTO;
            break;
        }
        case 'M': case 'm': {
            intersection->options.simulationMode = MANUAL;
            break;
        }
        case 'N': case 'n': {
            if (intersection->options.simulationMode == MANUAL) {
                return 1;
            }
            break;
        }
        case 'X': case 'x': {
            return -1;
            refresh();
        }
        default:
            break;
    }

    return 0;
}

int executeCommand(Intersection *intersection) {
    char c;
    clear();
    drawInitPanel(intersection);
    refresh();
    scanf(" %c", &c);
    switch (c) {
        case 'X': case 'x':
            return 0;
        case 'L': case 'l': {
            if (intersection->options.loadType == DATAFILE) {
                loadDataFromFile(intersection);
            }
            else {
                allocateCars(intersection, intersection->scheduledCars, intersection->scheduledCarsCount);
            }
            break;
        }
        case 'O': case 'o': {
            clear();
            handleIntersectionSettings(intersection);
            refresh();
            break;
        }
        case 'R': case 'r': {
            runSimulation(intersection);
            closeRenderer();
            break;
        }
        default: {
            fprintf(stderr, "ERROR: Invalid command.\n");
            break;
        }
    }
    return 1;
}
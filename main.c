#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "types.h"
#include "helpers.h"

void addToQueue(Queue *queue, Car car) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue is NULL.");
        exit(EXIT_FAILURE);
    }
    if (queue->cars == NULL) {
        fprintf(stderr, "ERROR: Queue memory is not allocated.\n");
        return;
    }
    if (queue->size >= MAX_CARS_IN_QUEUE) {
        fprintf(stderr, "ERROR: Exceeded the size of Queue");
        return;
    }
    queue->cars[queue->size] = car;
    queue->size++;
}

void deleteFromQueue(Queue *queue) {
    if (queue == NULL) {
        fprintf(stderr, "ERROR: Queue is NULL.");
        exit(EXIT_FAILURE);
    }
    if (queue->size == 0) {
        return;
    }
    for (int i = 1; i < queue->size; i++) {
        queue->cars[i - 1] = queue->cars[i];
    }
    queue->size--;
}

void validateQueue(Intersection *intersection, Car car) {
    int i = (int)car.location;
    addToQueue(&intersection->entries[i].queue, car);
}

Car initCar(int arrivalStep, Direction location, char carTypeText[20]) {
    static int ID = 0;

    //Direction random = (Direction)rand() % 4;
    Car car;

    car.ID = ID++;
    car.direction = getCarDirection(location);
    car.location = location;
    car.arrivalStep = arrivalStep;

    CarType carType;
    if (carTypeText != NULL) {
        carType = getCarTypeFromString(carTypeText);
    }
    else {
        carType = CAR_TYPE_COUNTER;
    }
    PrivilegeDeterminator determinator = isCarPrivileged(carType);
    car.type = carType;
    car.privileged = determinator.isPrivileged;
    car.state = WAITING;

    return car;
}

void loadDataFromFile(Intersection *intersection) {
    FILE *file = fopen("data.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: Cannot open scenario file for reading.\n");
        exit(EXIT_FAILURE);
    }

    int arrivalStep;
    char locationText;
    char carTypeText[20];

    while (fscanf(file, "%d %c %19s", &arrivalStep, &locationText, carTypeText) == 3) {
        Direction location = getDirectionFromString(&locationText);

        Car car = initCar(arrivalStep, location, carTypeText);
    }
}

Queue initQueue(Direction location) {
    Queue queue;
    queue.location = location;
    queue.cars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    if (queue.cars == NULL) fprintf(stderr, "ERROR: Cannot allocate memory for queue.cars.");
    queue.size = 0;
    return queue;
}

Entry* initEntries() {
    Entry* entries = malloc(sizeof(Entry) * MAX_ENTRIES);
    if (entries == NULL) return NULL;
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Direction location = (Direction)i;
        entries[i].location = location;
        entries[i].queue = initQueue(location);
    }
    return entries;
}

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

Intersection initIntersection() {
    Intersection intersection;
    intersection.lights = initTrafficLights();
    if (intersection.lights == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize lights for object Intersection.");
        exit(EXIT_FAILURE);
    }
    intersection.carsOnIntersection = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    intersection.scheduledCars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    intersection.completedCars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    intersection.carsOnIntersectionCount = 0;
    intersection.nextScheduledCar = 0;
    intersection.scheduledCarsCount = 0;
    intersection.completedCarsCount = 0;
    intersection.entries = initEntries();
    if (intersection.entries == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize entries for object Intersection.");
        exit(EXIT_FAILURE);
    }
    intersection.currentStep = 0;

    return intersection;
}

void print(Intersection *intersection) {
    int step = intersection->currentStep;
    printf("--------------------------------\n");
    printf("STEP %d:\n", step);
    printf("%s (N-S), %s (W-E)\n", getColorName(intersection->lights[0].color), getColorName(intersection->lights[1].color));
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

void processIntersection(Intersection *intersection) {
    int i = 0;
    while (i < intersection->carsOnIntersectionCount) {
        Car *car = &intersection->carsOnIntersection[i];
        if (car->state == WAITING) {
            car->state = PASSED;
            i++;
        }
        else if (car->state == PASSED) {
            if (intersection->completedCarsCount >= MAX_CARS_IN_QUEUE) {
                i++;
                continue;
            }
            car->state = PASSED;
            intersection->completedCars[intersection->completedCarsCount++] = *car;
            for (int j = i; j < intersection->carsOnIntersectionCount - 1; j++) {
                intersection->carsOnIntersection[j] = intersection->carsOnIntersection[j + 1];
            }
            intersection->carsOnIntersectionCount--;
        }
        else {
            i++;
        }
    }
}

void processQueues(Intersection *intersection) {
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;

        if (queue->size > 0) {
            TrafficLight *light = &intersection->lights[i];
            if (light->color == GREEN) {
                if (intersection->carsOnIntersectionCount >= MAX_CARS_IN_QUEUE) {
                    return;
                }
                Car car = queue->cars[0];

                intersection->carsOnIntersection[intersection->carsOnIntersectionCount++] = car;
                deleteFromQueue(queue);
            }
        }
    }
}

void processArrivals(Intersection *intersection) {
    while (intersection->nextScheduledCar < intersection->scheduledCarsCount) {
        int i = intersection->nextScheduledCar;

        Car car = intersection->scheduledCars[i];
        if (intersection->currentStep < car.arrivalStep) {
            break;
        }

        int location = (int)car.location;
        addToQueue(&intersection->entries[location].queue, car);
        intersection->nextScheduledCar++;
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

void allocateCars(Intersection *intersection, Car *cars) {
    intersection->scheduledCars = malloc(MAX_CARS_IN_QUEUE * sizeof(Car));

    if (intersection->scheduledCars == NULL) {
        fprintf(stderr, "ERROR: Cannot initialize scheduledCars for object Intersection.");
    }

    for (int i = 0; i < MAX_CARS_IN_QUEUE; i++) {
        intersection->scheduledCars[i] = cars[i];
    }
    intersection->nextScheduledCar = 0;
}

Intersection runSimulation(Intersection *intersection) {
    while (intersection->currentStep < 60) {
        print(intersection);
        executeStep(intersection);
    }
}

int executeCommand(Intersection *intersection) {
    char c;
    scanf(" %c", &c);
    switch (c) {
        case 'X': case 'x':
            return 0;
        case 'C': case 'c': {
            const Car car = initCar(0, NORTH, "TRUCK");
            addToQueue(&intersection->entries[(int)car.direction].queue, car);
            break;
        }
        case 'S': case 's':
            runSimulation(intersection);
            intersection->currentStep = 0;
            break;
        case 'P': case 'p':
            print(intersection);
            break;
        default:
            fprintf(stderr, "ERROR: Invalid command.");
            break;
    }
    return 1;
}

int main(void) {
    srand(time(NULL));
    Intersection intersection = initIntersection();
    while (executeCommand(&intersection));
    return 0;
}
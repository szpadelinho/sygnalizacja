#include "../headers/queue.h"
#include "../headers/simulation.h"
#include "../headers/render.h"
#include <stdio.h>
#include <stdlib.h>

Queue initQueue(Direction location) {
    Queue queue;
    queue.location = location;
    queue.cars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    if (queue.cars == NULL) {
        fprintf(stderr, "ERROR: Cannot allocate memory for queue.cars.");
        exit(EXIT_FAILURE);
    }
    queue.size = 0;
    return queue;
}

bool isCarOnIntersection(Car *car) {
    if (car == NULL) {
        return false;
    }

    return car->position.x > ROAD_BORDER_V_LEFT &&
           car->position.x < ROAD_BORDER_V_RIGHT &&
           car->position.y > ROAD_BORDER_H_TOP &&
           car->position.y < ROAD_BORDER_H_BOTTOM;
}

Position getNextPosition(Car *car) {
    Position next = car->position;

    switch (car->direction) {
        case NORTH:
            next.y--;
            break;
        case EAST:
            next.x++;
            break;
        case SOUTH:
            next.y++;
            break;
        case WEST:
            next.x--;
            break;
    }

    return next;
}

bool canCarMove(Intersection *intersection, Queue *queue, int i, Lights color) {
    if (intersection == NULL || queue == NULL || i < 0 || i >= queue->size) {
        return false;
    }

    Car *car = &queue->cars[i];

    //Target position to move
    Position nextPosition = getNextPosition(car);
    if (!isPositionFree(intersection, nextPosition)) {
        return false;
    }

    //Checking the distance of previous car
    if (i > 0) {
        Car *previousCar = &queue->cars[i - 1];
        int distance;

        switch (car->direction) {
            case NORTH: case SOUTH:
                distance = abs(car->position.y - previousCar->position.y);
                break;
            case EAST: case WEST:
                distance = abs(car->position.x - previousCar->position.x);
                break;
            default:
                return false;
        }

        if (distance <= 2) {
            return false;
        }
    }

    Car nextCar = *car;
    nextCar.position = nextPosition;
    bool enteringIntersection = !isCarOnIntersection(car) && isCarOnIntersection(&nextCar);

    if (enteringIntersection) {
        if (i != 0) {
            return false;
        }
        if (color != GREEN) {
            return false;
        }
        if (intersection->carsOnIntersectionCount >= MAX_CARS_IN_QUEUE) {
            return false;
        }
    }

    return true;
}

void processQueues(Intersection *intersection) {
    if (intersection == NULL) {
        fprintf(stderr, "ERROR: Intersection is NULL");
        return;
    }
    for (int i = 0; i < MAX_ENTRIES; i++) {
        Queue *queue = &intersection->entries[i].queue;
        TrafficLight *lights = &intersection->lights[i];

        for (int j = 0; j < queue->size; j++) {
            Car *car = &queue->cars[j];
            if (canCarMove(intersection, queue, j, lights->color)) {
                moveCar(car);
            }
        }

        if (queue->size == 0) {
            continue;
        }

        if (intersection->carsOnIntersectionCount >= MAX_CARS_IN_QUEUE) {
            continue;
        }

        Car *firstCar = &queue->cars[0];

        if (isCarOnIntersection(firstCar)) {
            firstCar->state = PASSING;

            intersection->carsOnIntersection[intersection->carsOnIntersectionCount++] = *firstCar;
            intersection->entries[firstCar->location].stats.inQueue--;
            intersection->entries[firstCar->location].stats.passing++;
            deleteFromQueue(queue);
        }
    }
}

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
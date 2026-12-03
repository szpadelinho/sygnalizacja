#include "../headers/queue.h"
#include <stdio.h>
#include <stdlib.h>

Queue initQueue(Direction location) {
    Queue queue;
    queue.location = location;
    queue.cars = malloc(sizeof(Car) * MAX_CARS_IN_QUEUE);
    if (queue.cars == NULL) fprintf(stderr, "ERROR: Cannot allocate memory for queue.cars.");
    queue.size = 0;
    return queue;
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
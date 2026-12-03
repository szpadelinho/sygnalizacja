#ifndef SYGNALIZACJA_QUEUE_H
#define SYGNALIZACJA_QUEUE_H
#include "types.h"

Queue initQueue(Direction location);
void processQueues(Intersection *intersection);
void addToQueue(Queue *queue, Car car);
void deleteFromQueue(Queue *queue);
void validateQueue(Intersection *intersection, Car car);

#endif //SYGNALIZACJA_QUEUE_H

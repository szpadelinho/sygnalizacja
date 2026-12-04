#ifndef SYGNALIZACJA_QUEUE_H
#define SYGNALIZACJA_QUEUE_H
#include "types.h"

Queue initQueue(Direction location);
void processQueues(Intersection *intersection);
void addToQueue(Queue *queue, Car car);
void deleteFromQueue(Queue *queue);
void validateQueue(Intersection *intersection, Car car);
bool canCarMove(Intersection *intersection, Queue *queue, int i, Lights color);
Position getNextPosition(Car *car);
bool isCarOnIntersection(Car *car);

#endif //SYGNALIZACJA_QUEUE_H

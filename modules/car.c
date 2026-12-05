#include "../headers/car.h"

#include <stddef.h>
#include "../headers/helpers.h"

Car initCar(int arrivalStep, Direction location, const char *carTypeText) {
    static int ID = 0;

    //Direction random = (Direction)rand() % 4;
    Car car;

    car.ID = ID++;
    car.direction = getCarDirection(location);
    car.location = location;
    car.arrivalStep = arrivalStep;

    car.position.x = 0;
    car.position.y = 0;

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

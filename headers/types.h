#ifndef SYGNALIZACJA_TYPES_H
#define SYGNALIZACJA_TYPES_H
#include <stdbool.h>

#define MAX_ENTRIES 4
#define MAX_TRAFFIC_LIGHTS 4
#define MAX_LANES 1
#define MAX_CARS_IN_QUEUE 20
#define MAX_CARS (MAX_CARS_IN_QUEUE * MAX_ENTRIES)
#define MAX_STEPS 60

#define RED_TIME 3
#define YELLOW_START_TIME 1
#define YELLOW_END_TIME 2
#define GREEN_TIME 24

typedef enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
} Direction;

typedef enum {
    PHASE_ALL_RED,
    PHASE_NS_YELLOW_WE_RED,
    PHASE_NS_GREEN_WE_RED,
    PHASE_NS_RED_WE_YELLOW,
    PHASE_NS_RED_WE_GREEN
} TrafficPhase;

typedef enum {
    MILITARY,
    SERVICE,
    MINI_TRUCK,
    TRUCK,
    SEDAN,
    COUPE,
    HATCHBACK,
    SUV,
    VAN,
    SPORT,
    HYPER,
    MICRO,
    CONVERTIBLE,
    OFF_ROAD,
    CROSSOVER,
    WAGON,
    MUSCLE,
    ROADSTER,
    MINIVAN,
    MINIBUS,
    BUS,
    TARGA,
    CAR_TYPE_COUNTER
} CarType;

typedef enum {
    RED,
    YELLOW,
    GREEN
} Lights;

typedef enum {
    WAITING,
    PASSING,
    PASSED,
    COMPLETED
} CarStates;

typedef enum {
    AUTO,
    MANUAL
} SimulationMode;

typedef enum {
    CONSOLE,
    DATAFILE,
    RANDOM
} LoadType;

typedef enum {
    NORMAL,
    CLOCK
} IntersectionMode;

typedef struct {
    int inQueue;
    int passing;
    int completed;
    int avgWait;
    int avgCross;
} Stats;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    SimulationMode simulationMode;
    LoadType loadType;
    IntersectionMode intersectionMode;
    bool isPaused;
} Options;

typedef struct {
    int ID;
    int arrivalStep;

    Direction direction; //direction to entry
    Direction location;  //location in entry

    CarType type;
    bool privileged;
    CarStates state;

    Position position;
} Car;

typedef struct {
    Direction location;
    Car* cars;
    int size;
} Queue;

typedef struct {
    Direction location;
    Queue queue; //cars awaiting
    Position position;
    Stats stats;
} Entry;

typedef struct {
    Direction location;  //where is
    Direction direction; //where to
    Lights color;
    Position position;
} TrafficLight;

typedef struct {
    Options options;

    TrafficLight* lights;
    Entry* entries;

    Car* scheduledCars;
    int nextScheduledCar;
    int scheduledCarsCount;

    Car* carsOnIntersection;
    int carsOnIntersectionCount;

    Car* completedCars;
    int completedCarsCount;

    int currentStep;
    int totalStep;
} Intersection;

typedef struct {
    bool isPrivileged;
    CarType carType;
} PrivilegeDeterminator;

#endif //SYGNALIZACJA_TYPES_H

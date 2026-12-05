#ifndef SYGNALIZACJA_RENDER_H
#define SYGNALIZACJA_RENDER_H

#include "types.h"

#define BOARD_LENGTH 40

// The point of this mechanic is to make sure the board is visually symmetric
#define BOARD_WIDTH (BOARD_LENGTH % 2 == 0 ? BOARD_LENGTH + 1 : BOARD_LENGTH)
#define BOARD_HEIGHT ((BOARD_WIDTH / 2) + 1)

#define ROAD_WIDTH_V 9
#define ROAD_HEIGHT_H ((ROAD_WIDTH_V / 2) + 1)

#define CENTER_X (BOARD_WIDTH / 2)
#define CENTER_Y (BOARD_HEIGHT / 2)

#define ROAD_BORDER_V_LEFT (CENTER_X - (ROAD_WIDTH_V / 2))
#define ROAD_BORDER_V_RIGHT (ROAD_BORDER_V_LEFT + ROAD_WIDTH_V - 1)

#define ROAD_BORDER_H_TOP (CENTER_Y - (ROAD_HEIGHT_H / 2))
#define ROAD_BORDER_H_BOTTOM (ROAD_BORDER_H_TOP + ROAD_HEIGHT_H - 1)

// #define NS_LANE_X (CENTER_X - (CENTER_X - ROAD_WIDTH_V))
// #define SN_LANE_X (CENTER_X + (CENTER_X - ROAD_WIDTH_V)))
// #define EW_LANE_Y (CENTER_Y - (CENTER_Y - ROAD_HEIGHT_H))
// #define WE_LANE_Y (CENTER_Y + (CENTER_Y - ROAD_HEIGHT_H))

#define NS_LANE_X (CENTER_X - 2)
#define SN_LANE_X (CENTER_X + 2)
#define EW_LANE_Y (CENTER_Y - 1)
#define WE_LANE_Y (CENTER_Y + 1)

void initRenderer();
void drawBoard();
void drawIntersection();
void drawInitPanel(Intersection *intersection);
void drawSettingsPanel(Intersection *intersection);
void closeRenderer();

void renderStatsForEntry(Entry *entry, int y, int x, const char* str, int color);
void renderDirectionSymbols(int y, int x, char c, int color);
TrafficLight findTrafficLightsLocation(Intersection *intersection, int y, int x);
void setTrafficLightsCoordinates(int *x, int *y, Direction location);
void setTrafficLightsValues(char *c, int *color, Lights value);
void renderTrafficLights(int offsetX, int offsetY, TrafficLight *lights);
void renderText(int y, int x, int color, const char *text, int valueA, int valueB);
void renderCar(Car *car, int offsetX, int offsetY);

#endif //SYGNALIZACJA_RENDER_H

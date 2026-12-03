#ifndef SYGNALIZACJA_RENDER_H
#define SYGNALIZACJA_RENDER_H

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20

#define ROAD_WIDTH_V 9
#define ROAD_HEIGHT_H ((ROAD_WIDTH_V / 2) + 1)

#define CENTER_X (BOARD_WIDTH / 2)
#define CENTER_Y (BOARD_HEIGHT / 2)

#define ROAD_BORDER_V_LEFT (CENTER_X - (ROAD_WIDTH_V / 2))
#define ROAD_BORDER_V_RIGHT (ROAD_BORDER_V_LEFT + ROAD_WIDTH_V - 1)

#define ROAD_BORDER_H_TOP (CENTER_Y - (ROAD_HEIGHT_H / 2))
#define ROAD_BORDER_H_BOTTOM (ROAD_BORDER_H_TOP + ROAD_HEIGHT_H - 1)

void initRenderer();
void drawBoard();
void drawIntersection();
void closeRenderer();

#endif //SYGNALIZACJA_RENDER_H

#ifndef SIMULATION_H
#define SIMULATION_H

#define WIDTH 1080
#define HEIGHT 720

#define GRAVITY 0.1f
#define MAX_VY 4.0f

typedef enum {
    EMPTY,
    SAND,
    WATER,
    STONE,
    STEAM
} Cell;

void simulation_init(void);
Cell simulation_get_cell(int x, int y);
void simulation_set_cell(int x, int y, Cell cell);

void simulation_update(void);
void simulation_reset(void);

#endif // !SIMULATION_H


#include "simulation.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

typedef enum {
    PHASE_GAS,
    PHASE_LIQUID,
    PHASE_SOLID_MOV,
    PHASE_SOLID_IMMOV
} Phase;

typedef struct {
    Phase phase;
    int   density;
    int   dispersion;
} CellProps;

static const CellProps props[] = {
    [EMPTY] = { PHASE_GAS,          0, 0 },
    [SAND]  = { PHASE_SOLID_MOV,    3, 0 },
    [WATER] = { PHASE_LIQUID,       2, 5 },
    [STONE] = { PHASE_SOLID_IMMOV, 10, 0 },
    [STEAM] = { PHASE_GAS,         -1, 3 },
};

static Cell grid[HEIGHT][WIDTH];
static bool updated[HEIGHT][WIDTH];
static float vy[HEIGHT][WIDTH];

static inline bool in_bounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

static bool can_enter(Cell mover, int x, int y) {
    if (!in_bounds(x, y)) return false;

    Cell target = grid[y][x];
    Phase tp = props[target].phase;
    if (tp == PHASE_SOLID_MOV || tp == PHASE_SOLID_IMMOV) return false;

    int dm = props[mover].density;
    int dt = props[target].density;
    return dm > 0 ? dt < dm : dt > dm;
}

static void swap_cells(int x1, int y1, int x2, int y2) {
    Cell tmp = grid[y1][x1];
    grid[y1][x1] = grid[y2][x2];
    grid[y2][x2] = tmp;

    float tv = vy[y1][x1];
    vy[y1][x1] = vy[y2][x2];
    vy[y2][x2] = tv;

    updated[y1][x1] = true;
    updated[y2][x2] = true;
}

static int scan_side(int x, int y, int dx, int range) {
    int best = 0;
    for (int i = 1; i <= range; i++) {
        int nx = x + dx * i;
        if (!in_bounds(nx, y) || grid[y][nx] != EMPTY) break;
        best = i;
    }
    return best;
}

void simulation_init(void) {
    srand((unsigned int)time(NULL));
    memset(grid, EMPTY, sizeof grid);
    memset(vy, 0, sizeof vy);
}

Cell simulation_get_cell(int x, int y) { return grid[y][x]; }

void simulation_set_cell(int x, int y, Cell cell) {
    if (!in_bounds(x, y)) return;
    grid[y][x] = cell;
    vy[y][x] = 0;
}

void simulation_update(void)
{
    memset(updated, 0, sizeof updated);

    for (int y = HEIGHT - 1; y >= 0; y--) {

        int step  = (rand() % 2 == 0) ? 1 : -1;
        int start = (step == 1) ? 0 : WIDTH - 1;

        for (int i = 0, x = start; i < WIDTH; i++, x += step) {

            Cell c = grid[y][x];
            if (c == EMPTY || updated[y][x]) continue;

            const CellProps *p = &props[c];
            if (p->phase == PHASE_SOLID_IMMOV) continue;

            int dy  = (p->density > 0) ? 1 : -1;
            int dir = (rand() % 2 == 0) ? -1 : 1;

            vy[y][x] += GRAVITY;
            if (vy[y][x] > MAX_VY) vy[y][x] = MAX_VY;

            int steps = (int)vy[y][x];
            if (steps < 1) steps = 1;

            int cy = y;
            bool blocked = false;
            for (int s = 0; s < steps; s++) {
                if (can_enter(c, x, cy + dy)) {
                    swap_cells(x, cy, x, cy + dy);
                    cy += dy;
                } else {
                    blocked = true;
                    break;
                }
            }

            if (blocked) vy[cy][x] = 0.0f;   // náraz -> rychlost pryč (částice už je na cy)
            if (cy != y) continue;

            if (can_enter(c, x + dir, y + dy)) {
                swap_cells(x, y, x + dir, y + dy);
                continue;
            }
            if (can_enter(c, x - dir, y + dy)) {
                swap_cells(x, y, x - dir, y + dy);
                continue;
            }

            if ((p->phase == PHASE_LIQUID || p->phase == PHASE_GAS) && p->dispersion > 0) {
                int d1 = scan_side(x, y,  dir, p->dispersion);
                int d2 = scan_side(x, y, -dir, p->dispersion);

                if (d1 > 0) {
                    swap_cells(x, y, x + dir * d1, y);
                } else if (d2 > 0) {
                    swap_cells(x, y, x - dir * d2, y);
                }
            }
        }
    }
}

void simulation_reset(void) {
    memset(grid, EMPTY, sizeof grid);
    memset(vy, 0, sizeof vy);
}

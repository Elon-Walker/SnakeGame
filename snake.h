#ifndef SNAKE_H
#define SNAKE_H

#define GRID_W 30
#define GRID_H 30
#define MAX_LEN (GRID_W * GRID_H)

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point body[MAX_LEN];
    int length;
    int dir;   // 0ио 1об 2вС 3ср
} Snake;

void snake_init(Snake* s);
int  snake_contains(const Snake* s, int x, int y);
void snake_move(Snake* s);
int  snake_hit_self(const Snake* s);

#endif

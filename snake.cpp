#include "snake.h"

void snake_init(Snake* s)
{
    s->length = 3;
    s->dir = 3; // 右

    // 初始在中间偏左
    int sx = GRID_W / 2;
    int sy = GRID_H / 2;
    for (int i = 0; i < s->length; i++) {
        s->body[i].x = sx - i;
        s->body[i].y = sy;
    }
}

int snake_contains(const Snake* s, int x, int y)
{
    for (int i = 0; i < s->length; i++) {
        if (s->body[i].x == x && s->body[i].y == y) return 1;
    }
    return 0;
}

void snake_move(Snake* s)
{
    for (int i = s->length - 1; i > 0; i--) {
        s->body[i] = s->body[i - 1];
    }

    if (s->dir == 0) s->body[0].y -= 1;
    else if (s->dir == 1) s->body[0].y += 1;
    else if (s->dir == 2) s->body[0].x -= 1;
    else if (s->dir == 3) s->body[0].x += 1;
}

int snake_hit_self(const Snake* s)
{
    for (int i = 1; i < s->length; i++) {
        if (s->body[0].x == s->body[i].x &&
            s->body[0].y == s->body[i].y) return 1;
    }
    return 0;
}

#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

#include "snake.h"
#include "score.h"

#define CELL 20
#define MARGIN 20
#define PANEL_W 220

typedef enum {
    MODE_NORMAL = 0,
    MODE_FAST = 1,
    MODE_NOWALL = 2
} GameMode;

typedef struct {
    Snake snake;
    Point food;
    int score;
    int gameOver;
    int paused;
    GameMode mode;
    int delayMs; // 帧延迟
} Game;

static Game g;

static int win_w(void) { return MARGIN * 2 + GRID_W * CELL + PANEL_W; }
static int win_h(void) { return MARGIN * 2 + GRID_H * CELL; }

static void spawn_food(void)
{
    int x, y;
    do {
        x = rand() % GRID_W;
        y = rand() % GRID_H;
    } while (snake_contains(&g.snake, x, y));
    g.food.x = x;
    g.food.y = y;
}

static int opposite_dir(int a, int b)
{
    return (a == 0 && b == 1) || (a == 1 && b == 0) ||
        (a == 2 && b == 3) || (a == 3 && b == 2);
}

static void game_init(GameMode mode)
{
    g.mode = mode;
    g.score = 0;
    g.gameOver = 0;
    g.paused = 0;
    g.delayMs = 120;

    snake_init(&g.snake);
    spawn_food();
}

static void handle_input(void)
{
    // 方向：用 GetAsyncKeyState 更顺滑
    int newDir = g.snake.dir;

    if (GetAsyncKeyState('W') & 0x8000) newDir = 0;
    else if (GetAsyncKeyState('S') & 0x8000) newDir = 1;
    else if (GetAsyncKeyState('A') & 0x8000) newDir = 2;
    else if (GetAsyncKeyState('D') & 0x8000) newDir = 3;

    if (!opposite_dir(newDir, g.snake.dir)) g.snake.dir = newDir;

    // 暂停：P
    static int lastP = 0;
    int curP = (GetAsyncKeyState('P') & 0x8000) ? 1 : 0;
    if (curP && !lastP) g.paused = !g.paused;
    lastP = curP;
}

static void update_game(void)
{
    if (g.paused) return;

    // 先移动
    snake_move(&g.snake);

    // 无墙模式：穿越
    if (g.mode == MODE_NOWALL) {
        if (g.snake.body[0].x < 0) g.snake.body[0].x = GRID_W - 1;
        if (g.snake.body[0].x >= GRID_W) g.snake.body[0].x = 0;
        if (g.snake.body[0].y < 0) g.snake.body[0].y = GRID_H - 1;
        if (g.snake.body[0].y >= GRID_H) g.snake.body[0].y = 0;
    }
    else {
        // 有墙：撞墙死
        if (g.snake.body[0].x < 0 || g.snake.body[0].x >= GRID_W ||
            g.snake.body[0].y < 0 || g.snake.body[0].y >= GRID_H) {
            g.gameOver = 1;
            return;
        }
    }

    // 撞自己
    if (snake_hit_self(&g.snake)) {
        g.gameOver = 1;
        return;
    }

    // 吃到食物
    if (g.snake.body[0].x == g.food.x && g.snake.body[0].y == g.food.y) {
        if (g.snake.length < MAX_LEN) g.snake.length++;
        g.score += 10;
        Beep(1000, 60);
        spawn_food();
    }

    // 加速模式：分数越高越快
    if (g.mode == MODE_FAST) {
        int d = 120 - (g.score / 10); // 每+10分减少1ms
        if (d < 45) d = 45;
        g.delayMs = d;
    }
    else {
        g.delayMs = 120;
    }
}

static void draw_cell(int gx, int gy, COLORREF color)
{
    int x1 = MARGIN + gx * CELL;
    int y1 = MARGIN + gy * CELL;
    int x2 = x1 + CELL;
    int y2 = y1 + CELL;
    setfillcolor(color);
    solidrectangle(x1, y1, x2, y2);
}

static void draw_grid_bg(void)
{
    // 背景
    setbkcolor(RGB(15, 15, 18));
    cleardevice();

    // 网格线（淡一些）
    setlinecolor(RGB(35, 35, 40));
    for (int i = 0; i <= GRID_W; i++) {
        int x = MARGIN + i * CELL;
        line(x, MARGIN, x, MARGIN + GRID_H * CELL);
    }
    for (int j = 0; j <= GRID_H; j++) {
        int y = MARGIN + j * CELL;
        line(MARGIN, y, MARGIN + GRID_W * CELL, y);
    }

    // 外边框
    setlinecolor(RGB(120, 120, 140));
    rectangle(MARGIN, MARGIN, MARGIN + GRID_W * CELL, MARGIN + GRID_H * CELL);
}

static void draw_panel(void)
{
    int px = MARGIN + GRID_W * CELL + 20;
    int py = MARGIN;

    settextstyle(18, 0, "Consolas");

    char buf[128];

    settextcolor(RGB(220, 220, 230));
    outtextxy(px, py, "Snake Game");

    sprintf_s(buf, "Mode: %s",
        (g.mode == MODE_NORMAL) ? "Normal" :
        (g.mode == MODE_FAST) ? "Fast" : "NoWall");
    outtextxy(px, py + 30, buf);

    sprintf_s(buf, "Score: %d", g.score);
    outtextxy(px, py + 55, buf);

    outtextxy(px, py + 90, "W/A/S/D: Move");
    outtextxy(px, py + 115, "P: Pause");
    outtextxy(px, py + 140, "ESC: Quit");

    // 排行榜
    outtextxy(px, py + 180, "Top 5:");
    int scores[TOP_N] = { 0 };
    int n = 0;
    score_load(scores, &n);
    for (int i = 0; i < n; i++) {
        sprintf_s(buf, "%d) %d", i + 1, scores[i]);
        outtextxy(px, py + 205 + i * 22, buf);
    }

    if (g.paused) {
        settextstyle(28, 0, "Consolas");
        settextcolor(RGB(255, 220, 120));
        outtextxy(MARGIN + 120, MARGIN + 250, "PAUSED");
        settextstyle(18, 0, "Consolas");
    }
}

static void render_game(void)
{
    draw_grid_bg();

    // 食物
    draw_cell(g.food.x, g.food.y, RGB(220, 70, 70));

    // 蛇：头更亮
    for (int i = 0; i < g.snake.length; i++) {
        COLORREF c = (i == 0) ? RGB(80, 220, 140) : RGB(50, 160, 110);
        // 防止有墙模式死之前越界绘制
        int x = g.snake.body[i].x;
        int y = g.snake.body[i].y;
        if (x >= 0 && x < GRID_W && y >= 0 && y < GRID_H) {
            draw_cell(x, y, c);
        }
    }

    draw_panel();
}

static int menu_select_mode(void)
{
    while (1) {
        cleardevice();

        setbkcolor(RGB(15, 15, 18));
        settextcolor(RGB(230, 230, 240));
        settextstyle(26, 0, "Consolas");

        outtextxy(60, 80, "Snake Game");
        outtextxy(60, 140, "1) Normal");
        outtextxy(60, 170, "2) Fast");
        outtextxy(60, 200, "3) NoWall");

        FlushBatchDraw();

        int ch = _getch();
        if (ch == 27) return -1;
        if (ch == '1') return MODE_NORMAL;
        if (ch == '2') return MODE_FAST;
        if (ch == '3') return MODE_NOWALL;
    }
}

static int gameover_screen(void)
{
    Beep(400, 250);
    score_update_top5(g.score);

    while (1) {
        cleardevice();

        setbkcolor(RGB(15, 15, 18));
        settextcolor(RGB(255, 210, 120));
        settextstyle(30, 0, "Consolas");

        outtextxy(80, 120, "GAME OVER");

        settextstyle(18, 0, "Consolas");
        settextcolor(RGB(230, 230, 240));

        char buf[64];
        sprintf_s(buf, "Your Score: %d", g.score);
        outtextxy(80, 170, buf);

        outtextxy(80, 220, "R: Restart   M: Menu   ESC: Quit");

        FlushBatchDraw();   // ⭐⭐⭐ 必须

        int ch = _getch();
        if (ch == 'r' || ch == 'R') return 1;
        if (ch == 'm' || ch == 'M') return 2;
        if (ch == 27) return 0;
    }
}

void bgm_start(void)
{
    PlaySoundA(
        "彩云是我写的信.wav",
        NULL,
        SND_FILENAME | SND_ASYNC | SND_LOOP
    );
}

void bgm_stop(void)
{
    PlaySoundA(NULL, NULL, 0);
}


int main(void)
{
    srand((unsigned)time(NULL));

    initgraph(win_w(), win_h());
    BeginBatchDraw();
    bgm_start();

    while (1) {
        int sel = menu_select_mode();
        if (sel < 0) break;

        game_init((GameMode)sel);

        while (!g.gameOver) {
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { g.gameOver = 1; break; }
            handle_input();
            update_game();
            render_game();
            FlushBatchDraw();
            Sleep(g.delayMs);
        }

        int act = gameover_screen();
        if (act == 0) break;         // quit
        else if (act == 2) continue; // menu
        // act == 1 restart: 继续按当前模式重开
        game_init(g.mode);
    }

    bgm_stop();
    EndBatchDraw();
    closegraph();
    return 0;
}

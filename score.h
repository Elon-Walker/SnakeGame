#ifndef SCORE_H
#define SCORE_H

#define TOP_N 5

void score_update_top5(int newScore);
void score_load(int outScores[], int* outCount);
void score_draw_panel(int x, int y);

#endif

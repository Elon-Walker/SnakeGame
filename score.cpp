#include "score.h"
#include <stdio.h>

static void sort_desc(int a[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (a[i] < a[j]) {
                int t = a[i];
                a[i] = a[j];
                a[j] = t;
            }
        }
    }
}

void score_load(int outScores[], int* outCount)
{
    FILE* fp = NULL;
    *outCount = 0;

    if (fopen_s(&fp, "score.txt", "r") != 0 || fp == NULL)
        return;

    while (*outCount < TOP_N &&
        fscanf_s(fp, "%d", &outScores[*outCount]) == 1) {
        (*outCount)++;
    }

    fclose(fp);
}

void score_update_top5(int newScore)
{
    int scores[TOP_N + 1] = { 0 };
    int count = 0;
    FILE* fp = NULL;

    /* 读取已有分数 */
    if (fopen_s(&fp, "score.txt", "r") == 0 && fp != NULL) {
        while (count < TOP_N &&
            fscanf_s(fp, "%d", &scores[count]) == 1) {
            count++;
        }
        fclose(fp);
    }

    /* 加入新分数 */
    scores[count++] = newScore;

    /* 排序（从大到小） */
    sort_desc(scores, count);

    if (count > TOP_N)
        count = TOP_N;

    /* 覆盖写回文件 */
    if (fopen_s(&fp, "score.txt", "w") != 0 || fp == NULL)
        return;

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d\n", scores[i]);
    }

    fclose(fp);
}

/* 这个函数在 main.cpp 里通过 score_load + outtextxy 显示 */
void score_draw_panel(int x, int y)
{
    (void)x;
    (void)y;
}

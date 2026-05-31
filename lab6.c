#include <stdio.h>
#include "../include/lab6.h"
#include "../include/add.h"

#define K 3
#define N 4

void lab6()
{
    int x[K][N];  // массив K x N
    int min, max; // минимальный и максимальный элементы
    int i, j;

    // ввод массива
    for (i = 0; i < K; i++)
        for (j = 0; j < N; j++)
            scanf("%d", &x[i][j]);

    // поиск минимума и максимума
    min = x[0][0];
    max = x[0][0];

    for (i = 0; i < K; i++)
        for (j = 0; j < N; j++)
        {
            if (x[i][j] < min)
                min = x[i][j];

            if (x[i][j] > max)
                max = x[i][j];
        }

    // замена элементов
    for (i = 0; i < K; i++)
    {
        for (j = 0; j < N; j++)
        {
            if (x[i][j] < 0)
                x[i][j] = min;   // отрицательные → min

            else if (x[i][j] > 0)
                x[i][j] = max;   // положительные → max
        }
    }

    // вывод массива
    for (i = 0; i < K; i++)
    {
        for (j = 0; j < N; j++)
            printf("%4d ", x[i][j]);

        printf("\n");
    }

    return 0;
}

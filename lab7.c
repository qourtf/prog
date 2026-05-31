#include <stdio.h>
#include "../include/lab7.h"
#include "../include/add.h"

#define MASK_EVEN 0x55555555 // маска для выделения бит на чётных позициях (биты 0, 2, 4, ...)
#define MASK_ODD  0xAAAAAAAA // маска для выделения бит на нечётных позициях (биты 1, 3, 5, ...)

void lab7() {
    long z; // исходное число
    unsigned long y; // беззнаковая копия для безопасной работы с битами

    printf("Enter number (f.e. 5): ");
    scanf("%x", &z);

    y = (unsigned long)z; // приводим к беззнаковому типу, чтобы избежать проблем с арифметическим сдвигом

    // (y & MASK_EVEN) << 1 - сдвигаем влево биты с чётных позиций, (y & MASK_ODD) >> 1 - сдвигаем вправо биты с нечётных позиций. объединяем результаты
    y = ((y & MASK_EVEN) << 1) | ((y & MASK_ODD) >> 1);

    z = (long)y; // преобразуем результат обратно к знаковому типу для вывода

    printf("Result: %x\n", z);

    return 0;
}

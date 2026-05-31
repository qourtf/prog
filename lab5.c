#include <stdio.h>
#include "../include/lab5.h"
#include "../include/add.h"

#define N 10

// quick sort для возрастающей сортировки
void quickSortAsc(int arr[], int left, int right)
{
    int i = left, j = right;
    int middle = arr[(left + right) / 2];

    while (i <= j)
    {
        while (arr[i] < middle)
            i++;

        while (arr[j] > middle)
            j--;

        if (i <= j)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j)
        quickSortAsc(arr, left, j);

    if (i < right)
        quickSortAsc(arr, i, right);
}

// quick sort для убывающей сортировки
void quickSortDesc(int arr[], int left, int right)
{
    int i = left, j = right;
    int middle = arr[(left + right) / 2];

    while (i <= j)
    {
        while (arr[i] > middle)
            i++;

        while (arr[j] < middle)
            j--;

        if (i <= j)
        {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j)
        quickSortDesc(arr, left, j);

    if (i < right)
        quickSortDesc(arr, i, right);
}

void lab5()
{
    int x[N];      // массив из N элементов
    int i;
    int sum_even;  // сумма чётных
    int sum_odd;   // сумма нечётных

    // ввод массива
    for (i = 0; i < N; i++)
        scanf("%d", &x[i]);

    // инициализация сумм
    sum_even = 0;
    sum_odd = 0;

    // вычисление сумм
    for (i = 0; i < N; i++)
    {
        if (x[i] % 2 == 0)
            sum_even = sum_even + x[i];
        else
            sum_odd = sum_odd + x[i];
    }

    // вывод наибольшей суммы
    if (sum_even > sum_odd)
        printf("Max sum = %d\n", sum_even);
    else
        printf("Max sum = %d\n", sum_odd);

    return 0;
}

void lab5_add()
{
    int x[N];
    int even[N], odd[N];
    int evenCount = 0, oddCount = 0;
    int i;

    // ввод массива
    printf("Enter 10 elements:\n", N);

    for (i = 0; i < N; i++)
        scanf("%d", &x[i]);

    // разделение на четные и нечетные
    for (i = 0; i < N; i++)
    {
        if (x[i] % 2 == 0)
            even[evenCount++] = x[i];
        else
            odd[oddCount++] = x[i];
    }

    // сортировка
    if (evenCount > 0)
        quickSortDesc(even, 0, evenCount - 1);

    if (oddCount > 0)
        quickSortAsc(odd, 0, oddCount - 1);

    // вывод четных (по убыванию)
    printf("\nOdd (decreasing):\n");
    for (i = 0; i < evenCount; i++)
        printf("%d ", even[i]);

    // вывод нечетных (по возрастанию)
    printf("\n\nEven (increasing):\n");
    for (i = 0; i < oddCount; i++)
        printf("%d ", odd[i]);

    printf("\n");

    return 0;
}


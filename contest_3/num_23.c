#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

// М - кол-во считываемых пар
// ans - кол-во способов построить пирамиду
int M, ans = 0;

// рекурсивноt создание яруса
// перебираем все возможные варианты построить ярус
// floor - кол-во блоков в новом ярусе
// length - длина предыдущего яруса по формуле из условия
// arr - массив доступных блоков
// arr[2k] - размер блока
// arr[2k+1] - кол-во блоков такого размера
int get_new_floor(int floor, int length, int *arr)
{
    // проверка на то, что использованы все блоки
    if (floor == 0)
    {
        for (int i = 0; i < 2 * M; i += 2)
        {
            if (arr[i+1] != 0)
            {
                return 0;
            }
        }
        return 1;
    }
    for (int i = 0; i < 2 * M; i += 2)
    {
        if (arr[i+1] >= floor && arr[i] * floor < length)
        {
            arr[i+1] -= floor;
            ans += get_new_floor(floor - 1, arr[i] * floor, arr);
            arr[i+1] += floor;
        }
    }
    return 0;
}

int main(void)
{
    int ret = scanf("%d", &M);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    int blocks[2*M];
    int cnt = 0;
    for (int i = 0; i < 2 * M; i += 2)
    {
        ret = scanf("%d", &blocks[i]);
        ret += scanf("%d", &blocks[i+1]);
        VERIFY_CONTRACT(ret == 2, "Error in the inputted data.\n");
        cnt += blocks[i+1];
    }
    // i - кол-во блоков в нижнем ярусе
    int i = 1;
    while (1)
    {
        cnt -= i;
        if (cnt <= 0) break;
        i++;
    }
    // если число всех блоков не разбивается на ярусы 1, 2, 3...
    // пирамиду построить нельзя
    if (cnt < 0)
    {
        printf("No\n");
        return 0;
    }
    get_new_floor(i, INT_MAX, blocks);
    if (ans > 0)
    {
        printf("Yes\n");
    } else
    {
        printf("No\n");
    }

    return 0;
}
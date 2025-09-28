#include <stdio.h>

int main()
{
    unsigned long long mask = 0;
    int N;

    // Ввод размера набора
    scanf("%d", &N);
    unsigned long long array[N];

    for (int i = 0; i < N; i++)
    {
        unsigned long long num;
        scanf("%llu", &num);
        array[i] = num;

        // Применяем операцию XOR для накопления информации о числе
        mask ^= num;
    }

    // Теперь в маске содержатся три уникальных числа
    unsigned long long unique1 = 0, unique2 = 0, unique3 = 0;

    // Найдем первое уникальное число
    unsigned long long bit = mask & (-mask);
    int i = 0;
    while (bit)
    {
        if (array[i] & bit) {
            unique1 ^= array[i];
        }
        bit >>= 1;
        i++;
    }

    // Найдем второе уникальное число
    bit = mask ^ unique1;
    i = 0;
    while (bit) {
        if (array[i] & bit) {
            unique2 ^= array[i];
        }
        bit >>= 1;
        i++;
    }

    // Третье уникальное число уже известно
    unique3 = mask ^ unique1 ^ unique2;

    // Сортируем уникальные числа
    if (unique1 > unique2) {
        unsigned long long tmp = unique1;
        unique1 = unique2;
        unique2 = tmp;
    }
    if (unique1 > unique3) {
        unsigned long long tmp = unique1;
        unique1 = unique3;
        unique3 = tmp;
    }
    if (unique2 > unique3) {
        unsigned long long tmp = unique2;
        unique2 = unique3;
        unique3 = tmp;
    }

    // Выводим результат
    printf("%llu %llu %llu\n", unique1, unique2, unique3);

    return 0;
}
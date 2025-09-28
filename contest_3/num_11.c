#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

int gcd(int a, int b) // greatest common divisor
{
    // алгоритм Евклида
    while (a && b)
    {
        if (a > b)
        {
            a %= b;
        } else
        {
            b %= a;
        }
    }
    return a | b;
}

int lcm(int a, int b) // least common multiple
{
    return (a * b) / gcd(a, b);
}

// №13
// Сложение дробей
int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    if (N < 2 || N > 5)
    {
        printf("I can calculate the sum of 2-5 fractions\n");
    }
    int fractions[N*2];
    // least common denominator
    int lcd = 1;
    for (int i = 0; i < N * 2; i++)
    {
        int ret = scanf("%d", &fractions[i]);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
        if (i % 2 == 1) // считали знаменатель
        {
            lcd = lcm(lcd, fractions[i]);
        }
    }
    int numerator = 0;
    for (int i = 0; i < N * 2; i += 2)
    {
        numerator += fractions[i] * (lcd / fractions[i+1]);
    }
    // упрощение дроби
    int gcd_frac = gcd(numerator, lcd);
    numerator /= gcd_frac;
    lcd /= gcd_frac;
    printf("%d %d %d\n", numerator / lcd, numerator % lcd, lcd);

    return 0;
}
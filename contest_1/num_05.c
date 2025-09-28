#include <stdio.h>


int main(void)
{
    int sum;  // сумма
    scanf("%d", &sum);

    // i - счетчик для отслеживания действия (+ или *)
    // num - текущ. число
    // prev - последнее добавленное
    int i = 1, num, prev = 1;
    scanf("%d", &num);
    while (num)
    {

        switch (i % 2)
        {
            case 1:  // действие сложения
                sum += num;
                prev = num;
                break;
            case 0:
            // предыдущее сложение заменяется на умножение
            // в сиду приоритета действий
                sum += prev * (num - 1);
                break;
            default:
                break;
        }

        i++;
        scanf("%d", &num);

    }

    printf("%d\n", sum);

    return 0;
}
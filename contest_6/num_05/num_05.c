#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *input = fopen("input.txt", "r");
    if (!input) {
        perror("Ошибка открытия файла input.txt");
        return EXIT_FAILURE;
    }

    long long result = 0;
    long long num;
    char operator = '+';

    while (fscanf(input, "%lld", &num) > 0) {
        if (operator == '+')
        {
            result += num;
        } else if (operator == '-')
        {
            result -= num;
        }
        char c;
        while((c = fgetc(input)) != '+' && c != '-' && c != EOF)
            ;
        operator = c;
    }
    fclose(input);

    FILE *output = fopen("output.txt", "w");
    if (!output) {
        perror("Ошибка открытия файла output.txt");
        fclose(input);
        return EXIT_FAILURE;
    }
    fprintf(output, "%lld", result);

    fclose(output);
    return EXIT_SUCCESS;
}
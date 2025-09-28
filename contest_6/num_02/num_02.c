#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

int main(void)
{
    FILE *file = fopen("input.txt", "r");
    if (file == NULL)
    {
        printf("Error opening \"input.txt\" .\n");
        return 1;
    }
    int N, M;
    int ret = fscanf(file, "%d%d", &N, &M);
    VERIFY_CONTRACT(ret == 2, "Error in the inputted data.\n");

    int b;
    for (int i = 0; i < M - 1; i++) fscanf(file, "%*d");
    ret = fscanf(file, "%d", &b);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");

    fclose(file);

    file = fopen("output.txt", "w");
    for (int i = 0; i < N; i++)
    {
        fprintf(file, "%d ", b++);
        if (b == N + 1)
            b = 1;
    }
    fclose(file);

    return 0;
}
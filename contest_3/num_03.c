#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_RECURSION_DEPTH 100000

int reverse(int rec_depth)
{
    VERIFY_CONTRACT(rec_depth < MAX_RECURSION_DEPTH, "The maximum recursion depth has been exceeded.\n");
    int num;
    int ret = scanf("%d", &num);
    VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    if (num == 0)
    {
        return 0;
    }
    reverse(++rec_depth);
    printf("%d ", num);
    return 0;
}

int main(void)
{
    reverse(0);

    return 0;
}
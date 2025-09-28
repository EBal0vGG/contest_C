#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

#define MAX_CITIES 10
#define MAX_LENGTH 20

static inline int max(int a, int b)
{
    return (a > b ? a : b);
}

int get_len_game(int N, int current, char cities[N][MAX_LENGTH + 1], int visited[MAX_CITIES], int depth, char lst_letter)
{
    visited[current] = 1;
    int len_game = depth;

    for (int i = 0; i < N; i++)
    {
        if (!visited[i] && lst_letter == cities[i][0])
        {
            len_game = max(len_game, get_len_game(N, i, cities, visited, depth + 1, cities[i][strlen(cities[i]) - 1]));
        }
    }

    visited[current] = 0;

    return len_game;
}

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1 && N <= 10, "Error in the inputted data.\n");

    char cities[N][MAX_LENGTH + 1];
    for (int i = 0; i < N; i++)
    {
        ret = scanf("%s", cities[i]);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
    }

    int max_depth = 0;
    int len_game[MAX_CITIES];
    int visited[MAX_CITIES] = {0};

    for (int i = 0; i < N; i++)
    {
        len_game[i] = get_len_game(N, i, cities, visited, 1, cities[i][strlen(cities[i]) - 1]);
        max_depth = max(max_depth, len_game[i]);
    }

    printf("%d\n", max_depth);
    for (int i = 0; i < N; i++)
    {
        if (len_game[i] == max_depth)
        {
            printf("%s\n", cities[i]);
        }
    }

    return 0;
}
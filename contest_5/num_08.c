#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Node
{
    int x;
    int y;
} Node;

// Возможные ходы коня
const int dx[] = {-2, -2, -1, 1, 2, 2, 1, -1};
const int dy[] = {-1, 1, 2, 2, 1, -1, -2, -2};

// Проверяем, находится ли клетка в пределах доски
int is_valid(int N, int x, int y)
{
    return (x >= 0 && x < N && y >= 0 && y < N);
}

// Функция для поиска минимального количества ходов
int min_moves(int N, Node start, Node end)
{
    // Координаты начальной и конечной клетки
    int sx = start.x, sy = start.y;
    int ex = end.x, ey = end.y;

    // Очередь для BFS
    Node* queue = malloc(sizeof(Node) * N * N); // Динамическое выделение памяти под очередь
    int front = 0, rear = 0;

    // Матрица для хранения количества ходов до каждой клетки
    int dist[N][N];
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            dist[i][j] = INT_MAX;
        }
    }
    dist[sx][sy] = 0;

    // Помещаем начальную клетку в очередь
    queue[rear++] = start;

    while (front < rear)
    {
        Node current = queue[front++];

        if (current.x == ex && current.y == ey)
        {
            free(queue); // Освобождаем память
            return dist[current.x][current.y]; // Вернули минимальное количество ходов
        }

        for (int k = 0; k < 8; k++)
        {
            int nx = current.x + dx[k];
            int ny = current.y + dy[k];

            if (is_valid(N, nx, ny) && dist[nx][ny] == INT_MAX)
            {
                dist[nx][ny] = dist[current.x][current.y] + 1;
                queue[rear++] = (Node){nx, ny}; // Добавление новой клетки в очередь
            }
        }
    }

    free(queue); // Освобождаем память
    return -1; // Не удалось добраться до конечной клетки
}

int main(void)
{
    int N;
    Node start, end;

    scanf("%d", &N);
    scanf("%d %d", &start.x, &start.y);
    scanf("%d %d", &end.x, &end.y);

    start.x--;
    start.y--;
    end.x--;
    end.y--;

    int result = min_moves(N, start, end);

    if (result != -1)
    {
        printf("%d\n", result);
    } else
    {
        printf("-1\n");
    }

    return 0;
}
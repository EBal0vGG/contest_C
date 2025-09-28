#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

typedef struct
{
    int *data;
    int len;
    int size;
} Vector;

void vector_alloc(Vector *vec, int size)
{
    int *data = (int *) calloc(size, sizeof(int));
    vec->data = data;
    vec->size = size;
    vec->len = 0;
}

void vector_free(Vector *vec)
{
    free(vec->data);
}

void vector_set(Vector *vec, int element)
{
    if (vec->len == vec->size)
    {
        int *new_vec = (int *) realloc(vec->data, vec->size * 2 * sizeof(int));
        if (new_vec != NULL)
        {
            vec->data = new_vec;
            vec->size *= 2;
        } else
        {
            printf("No memory.\n");
            return;
        }
    }
    vec->data[vec->len] = element;
    vec->len++;
}

void vector_get(Vector *vec, int index, int *element)
{
    *element = vec->data[index];
}


int main(void)
{
    // аллоцируем массив
    Vector vector;
    vector_alloc(&vector, 10);
    // считываем данные до нуля, изменяя размер массива,
    // если это требуется
    // =============================================================
    int num;
    do
    {
        int ret = scanf("%d", &num);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
        vector_set(&vector, num);
    } while (num);
    // =============================================================
    int ans = 0, length = vector.len - 1;
    int lst_el;
    vector_get(&vector, length - 1, &lst_el);
    for (int i = 0; i < length; i++)
    {
        int i_el;
        vector_get(&vector, i, &i_el);
        ans += i_el < lst_el;
    }
    printf("%d\n", ans);
    vector_free(&vector);

    return 0;
}
#include <stdio.h>

#define max(a, b) ({int _a = (a), _b = (b); _a > _b ? _a : _b;})
#define make_int_arr(size) \
int size, num_##size; \
    scanf("%d", &size); \
    int arr_##size[size]; \
    for (int i = 0; i < size; i++) \
    { \
        scanf("%d", &num_##size); \
        arr_##size[i] = num_##size; \
    }

// №3
// Чередовать два массива

int main(void)
{
    make_int_arr(N)
    make_int_arr(M)

    for (int i = 0; i < max(N, M); i++)
    {
        if (i < N)
        {
            printf("%d ", arr_N[i]);
        }
        if (i < M)
        {
            printf("%d ", arr_M[i]);
        }
    }
    return 0;
}

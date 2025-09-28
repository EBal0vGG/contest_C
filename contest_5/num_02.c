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
    int **data;
    int size;
} Matrix;

typedef enum
{
    // Операция выполнена без ошибок
    RET_OK = 0,
    // Операция не выполнена, т.к. для её выполнения не хватает памяти
    RET_NOMEM = 1,
    // Операция не выполнена, т.к. аргументы операции некорректны
    RET_INVAL = 2,
    // Операция не выполнена, т.к. операция с файлом вернула ошибку
    RET_FILEIO = 3
} RetCode;

const char* retcode_str(RetCode code)
{
    switch (code)
    {
        case RET_OK:
        {
            return "everything is ok";
        }
        case RET_NOMEM:
        {
            return "not enough memory";
        }
        case RET_INVAL:
        {
            return "invalid argument";
        }
        case RET_FILEIO:
        {
            return "failed file operation";
        }
        default:
        {
            return "invalid return code";
        }
    }
}

RetCode matrix_alloc(Matrix* mat, int size)
{
    if (mat == NULL)
    {
        return RET_INVAL;
    }

    int **data = (int **) calloc(size, sizeof(int *));
    if (data == NULL)
    {
        return RET_NOMEM;
    }

    for (int y = 0; y < size; y++)
    {
        data[y] = (int *) calloc(size, sizeof(int));
        if (data[y] == NULL)
        {
            return RET_NOMEM;
        }
    }

    mat->data = data;
    mat->size = size;

    return RET_OK;
}

RetCode matrix_free(Matrix* mat)
{
    if (mat == NULL || mat->data == NULL)
    {
        return RET_INVAL;
    }

    for (int y = 0; y < mat->size; y++)
    {
        if (mat->data[y] == NULL)
        {
            return RET_INVAL;
        }

        free(mat->data[y]);
    }

    free(mat->data);

    mat->data = NULL;

    return RET_OK;
}

RetCode matrix_get(const Matrix *mat, int y, int x, int *element)
{
    if (mat == NULL    || mat->data    == NULL ||
        y >= mat->size || mat->data[y] == NULL || x >= mat->size)
    {
        return RET_INVAL;
    }

    *element = mat->data[y][x];

    return RET_OK;
}

RetCode matrix_set(const Matrix *mat, int y, int x, int element)
{
    if (mat == NULL    || mat->data    == NULL ||
        y >= mat->size || mat->data[y] == NULL || x >= mat->size)
    {
        return RET_INVAL;
    }

    mat->data[y][x] = element;

    return RET_OK;
}

RetCode matrix_get_trace(const Matrix *mat, long *trace)
{
    if (mat == NULL || mat->data == NULL || trace == NULL)
    {
        return RET_INVAL;
    }

    long trace_val = 0;
    for (int i = 0; i < mat->size; i++)
    {
        trace_val += mat->data[i][i];
    }

    *trace = trace_val;

    return RET_OK;
}

int main(void)
{
    int N;
    int ret = scanf("%d", &N);
    VERIFY_CONTRACT(ret == 1 && N > 0, "Error in the inputted data.\n");
    Matrix matrix_array[N];
    Matrix max_trace_matrix;
    long max_trace;
    for (int i = 0; i < N; i++)
    {
        int size;
        ret = scanf("%d", &size);
        VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
        ret = matrix_alloc(&matrix_array[i], size);
        VERIFY_CONTRACT(ret == RET_OK,
        "Unable to allocate matrix: %s\n",
        retcode_str(ret));
        for (int y = 0; y < size; y++)
        {
            for (int x = 0; x < size; x++)
            {
                int num;
                ret = scanf("%d", &num);
                VERIFY_CONTRACT(ret == 1, "Error in the inputted data.\n");
                ret = matrix_set(&matrix_array[i], y, x, num);
                VERIFY_CONTRACT(ret == RET_OK,
                "Unable to set matrix[%d][%d]: %s\n", y, x, retcode_str(ret));
            }
        }
        if (i == 0)
        {
            max_trace_matrix = matrix_array[0];
            ret = matrix_get_trace(&max_trace_matrix, &max_trace);
            VERIFY_CONTRACT(ret == RET_OK,
            "Unable to get trace of matrix: %s\n", retcode_str(ret));
            continue;
        }
        long new_trace;
        ret = matrix_get_trace(&matrix_array[i], &new_trace);
        VERIFY_CONTRACT(ret == RET_OK,
        "Unable to get trace of matrix: %s\n", retcode_str(ret));
        if (new_trace > max_trace)
        {
            max_trace_matrix = matrix_array[i];
            max_trace = new_trace;
        }
    }

    int size = max_trace_matrix.size;
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            int num;
            ret = matrix_get(&max_trace_matrix, y, x, &num);
            VERIFY_CONTRACT(ret == RET_OK,
            "Unable to get matrix[%d][%d]: %s\n", y, x, retcode_str(ret));
            printf("%d ", num);
        }
        printf("\n");
    }

    for (int i = 0; i < N; i++)
    {
        ret = matrix_free(&matrix_array[i]);
        VERIFY_CONTRACT(ret == RET_OK,
        "Unable to free matrix: %s\n", retcode_str(ret));
    }

    return 0;
}
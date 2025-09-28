#include <stdio.h>
#include <stdlib.h>

typedef struct Bin_heap
{
    int *data;
    int size;
    int cnt_nodes;
} Bin_heap;

Bin_heap *allocate_heap(void)
{
    Bin_heap *bheap = (Bin_heap *) malloc(sizeof(Bin_heap));
    bheap->data = (int *) malloc(4 * sizeof(int));
    bheap->size = 4;
    bheap->cnt_nodes = 0;
    return bheap;
}

void append(Bin_heap *bheap, int num)
{
    if (bheap->size == bheap->cnt_nodes)
    {
        int *new_data = realloc(bheap->data, bheap->size * 2 * sizeof(int));
        bheap->data = new_data;
        bheap->size *= 2;
    }
    bheap->data[bheap->cnt_nodes] = num;
    bheap->cnt_nodes++;
}

int main(void)
{
    FILE *file = fopen("input.bin", "rb");

    if (file == NULL)
    {
        printf("Не удалось открыть файл.\n");
        return 1;
    }

    Bin_heap *bheap = allocate_heap();
    int num;
    while (fread(&num, sizeof(int), 1, file) == 1)
    {
        append(bheap, num);
    }
     fclose(file);
     int len = bheap->cnt_nodes;
     int max_heap = 1;
     int min_heap = 1;
     for (int i = 0; i < len; i++)
     {
        if (2 * i + 1 < len)
        {
            max_heap *= bheap->data[i] >= bheap->data[2 * i + 1];
            min_heap *= bheap->data[i] <= bheap->data[2 * i + 1];
        }
        if (2 * i + 2 < len)
        {
            max_heap *= bheap->data[i] >= bheap->data[2 * i + 2];
            min_heap *= bheap->data[i] <= bheap->data[2 * i + 2];
        }
     }

    file = fopen("output.bin", "wb");

    if (file == NULL)
    {
        printf("Не удалось создать файл.\n");
        return 1;
    }

    int ans = (min_heap ? 1 : (max_heap ? -1 : 0));

    fwrite(&ans, sizeof(int), 1, file);
    fclose(file);

    return 0;
}
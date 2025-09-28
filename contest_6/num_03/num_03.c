#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node
{
    int value;
    int index;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct Doubly_linked_list
{
    Node *head;
    Node *tail;
} Doubly_linked_list;

void add_last(Doubly_linked_list *list, int elem)
{
    Node *new = malloc(sizeof(Node));
    new->value = elem;
    new->next = NULL;
    if (list->head == NULL)
    {
        list->head = new;
        list->tail = new;
        new->index = 0;
        new->prev = NULL;
    } else
    {
        new->index = list->tail->index + 1;
        new->prev = list->tail;
        list->tail->next = new;
        list->tail = new;
    }
}

void quick_sort(Doubly_linked_list *list, Node *left, Node *right)
{
    int comp, mid, tmp;
    mid = (left->index + right->index) / 2;
    Node *i_elem, *j_elem; 
    i_elem = left; j_elem = right;
    Node *elem = left;
    // while (elem->index != mid)
    //     elem = elem->next;
    comp = left->value;
    do
    {
        while (i_elem != NULL && i_elem->value < comp && i_elem->index < right->index)
            i_elem = i_elem->next;
        while (j_elem != NULL && comp < j_elem->value && j_elem->index > left->index)
            j_elem = j_elem->prev;
        if (i_elem != NULL && j_elem != NULL && i_elem->index <= j_elem->index)
        {
            tmp = i_elem->value;
            i_elem->value = j_elem->value;
            j_elem->value = tmp;
            i_elem = i_elem->next;
            j_elem = j_elem->prev;
        }
    } while (i_elem != NULL && j_elem != NULL && i_elem->index <= j_elem->index);
    if (j_elem != NULL && left->index < j_elem->index)
        quick_sort(list, left, j_elem);
    if (i_elem != NULL && i_elem->index < right->index)
        quick_sort(list, i_elem, right);
}


int main(void)
{
    FILE *file = fopen("input_1.txt", "r");
    if (file == NULL)
    {
        printf("Ошибка при открытии файла.\n");
        return 1;
    }

    Doubly_linked_list list = {NULL, NULL};
    int num;
    while (fscanf(file, "%d", &num) != EOF)
    {
        add_last(&list, num);
    }
    fclose(file);

    if (list.head == NULL) return 0;

        // Засекаем время начала сортировки
    clock_t start_time = clock();

    quick_sort(&list, list.head, list.tail);

    // Засекаем время окончания сортировки
    clock_t end_time = clock();

    // Вычисляем и выводим время выполнения
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Время выполнения сортировки: %f секунд\n", time_taken);

    file = fopen("output.txt", "w");
    Node *elem = list.head;
    while (elem)
    {
        fprintf(file, "%d ", elem->value);
        elem = elem->next;
    }
    fclose(file);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>

#define VERIFY_CONTRACT(contract, format, ...) \
    do {                                       \
        if (!(contract)) {                     \
            printf((format), ##__VA_ARGS__);   \
            exit(EXIT_FAILURE);                \
        }                                      \
    } while (0)

typedef struct Node
{
    int val;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct List
{
    Node *head;
    Node *tail;
} List;

Node* add_last(List *list, int val)
{
    Node *new = malloc(sizeof(Node));
    new->val = val;
    new->next = NULL;
    if (list->head == NULL)
    {
        list->head = new;
        list->tail = new;
        new->prev = NULL;
    } else
    {
        new->prev = list->tail;
        list->tail->next = new;
        list->tail = new;
    }
    return new;
}

List* make_list(int N, Node **arr)
{
    List *list = (List *) malloc(sizeof(List));
    list->head = NULL;
    list->tail = NULL;
    for (int i = 1; i < N + 1; i++)
    {
        arr[i] = add_last(list, i);
    }
    return list;
}

void free_list(List *list)
{
    Node *curr = list->head;
    while (curr != NULL)
    {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
    free(list);
}

void rearrange_elements(List *list, Node *b, Node *c)
{
    if (list->head == b) return;

    if (b->prev) b->prev->next = c->next;
    if (c->next) c->next->prev = b->prev;
    c->next = list->head;
    list->head->prev = c;
    b->prev = NULL;
    list->head = b;
}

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

    // создаем массив для доступа к любому узлу списка по его значению
    Node ** array = (Node **) malloc((N + 1) * sizeof(Node *));
    List *list = make_list(N, array);

    for (int i = 0; i < M; i++)
    {
        int b, c;
        fscanf(file, "%d%d", &b, &c);
        rearrange_elements(list, array[b], array[c]);
    }

    fclose(file);

    file = fopen("output.txt", "w");

    Node *elem = list->head;
    while (elem)
    {
        fprintf(file, "%d ", elem->val);
        elem = elem->next;
    }

    fclose(file);

    free_list(list);
    free(array);

    return 0;
}
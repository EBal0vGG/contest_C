#include <stdio.h>
#include <stdlib.h>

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

List *list_allocation(void)
{
    List *list = (List *) malloc(sizeof(List));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

Node* create_new(int value)
{
    Node *new = (Node *) malloc(sizeof(Node));
    new->val = value;
    new->next = NULL;
    new->prev = NULL;
    return new;
}

void add_last(List *list, int val)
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
}

void remove_all_occurrences(List *list, int value)
{
    Node *curr = list->head;
    while (curr)
    {
        if (curr->val == value)
        {
            if (curr->prev != NULL)
                curr->prev->next = curr->next;
            else
                list->head = curr->next;

            if (curr->next != NULL)
                curr->next->prev = curr->prev;

            Node* next = curr->next;
            free(curr);
            curr = next;
        } else
        {
            curr = curr->next;
        }
    }
}

int main(void)
{
    FILE *file = fopen("input.txt", "r");
    if (file == NULL)
    {
        printf("Error opening \"input.txt\" .\n");
        return 1;
    }

    List *list_1 = list_allocation();
    List *list_2 = list_allocation();

    int num;
    while (fscanf(file, "%d", &num) == 1)
    {
        if (num == -1) break;
        add_last(list_1, num);
    }
    while (fscanf(file, "%d", &num) == 1)
    {
        if (num == -1) break;
        add_last(list_2, num);
    }
    fclose(file);

    Node *elem = list_2->head;
    while (elem)
    {
        remove_all_occurrences(list_1, elem->val);
        elem = elem->next;
    }

    file = fopen("output.txt", "w");
    if (file == NULL)
    {
        printf("Error opening \"input.txt\" .\n");
        return 1;
    }

    elem = list_1->head;
    while (elem)
    {
        fprintf(file, "%d ", elem->val);
        elem = elem->next;
    }

    fclose(file);

    return 0;
}
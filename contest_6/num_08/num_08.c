#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    char c;
    struct Node *next;
} Node;

typedef struct Singly_linked_list
{
    Node *head;
    Node *tail;
} Singly_linked_list;

Singly_linked_list *list_allocation(void)
{
    Singly_linked_list *list = (Singly_linked_list *) malloc(sizeof(Singly_linked_list));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void free_list(Singly_linked_list *list)
{
    Node *curr = list->head;
    while (curr != NULL)
    {
        Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
}

void add_last(Singly_linked_list *list, char elem)
{
    Node *new = (Node *) malloc(sizeof(Node));
    new->c = elem;
    new->next = NULL;
    if (list->head == NULL)
    {
        list->head = new;
        list->tail = new;
    } else
    {
        list->tail->next = new;
        list->tail = new;
    }
}

void del_mid_let(Singly_linked_list *list, int len)
{
    Node *elem = list->head;
    if (len == 1)
    {
        free(elem);
        list->head = NULL;
        return;
    }
    int mid = len / 2;
    for (int i = 0; i < mid - 1; i++)
    {
        elem = elem->next;
    }
    Node *del = elem->next;
    elem->next = del->next;
    free(del);
}

int write_word(FILE *file, Singly_linked_list *list)
{
    Node *elem = list->head;
    while (elem != NULL)
    {
        fputc(elem->c, file);
        elem = elem->next;
    }
    return list->head != NULL;
}

int main(void)
{
    FILE *file_in = fopen("words.in", "r");
    if (file_in == NULL)
    {
        printf("Не удалось открыть файл \"words.in\".\n");
        return 1;
    }
    FILE *file_out = fopen("words.out", "w");
    if (file_out == NULL)
    {
        printf("Не удалось открыть файл \"words.out\".\n");
        return 1;
    }

    Singly_linked_list *list = list_allocation();

    char c;
    int len = 0;
    int printed_smth = 0;
    while ((c = fgetc(file_in)) != EOF)
    {
        if (c == ' ' || c == '.')
        {
            if (len % 2 == 1)
            {
                del_mid_let(list, len);
            }
            if (printed_smth && len > 1)
            {
                fputc(' ', file_out);
            }
            printed_smth = (write_word(file_out, list) == 1 ? 1 : printed_smth);
            free_list(list);
            if (c != '.')
            {
                list = list_allocation();
            }
            len = 0;
            continue;
        }

        add_last(list, c);
        len++;
    }
    fputc('.', file_out);

    fclose(file_in);
    fclose(file_out);

    return 0;
}
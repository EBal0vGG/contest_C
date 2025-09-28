#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26
#define MAX_LEN 2000

typedef struct Node // вместо массива (26) ссылок на дочерние узлы
{                   // использовать динамический массив
    unsigned char letter : 5;
    unsigned char size_nodes_arr : 5;
    struct Node **children;
} Node;

Node *create_node(void) __attribute__((optimize("-O3")));

Node *create_node(void) // добавить аллокацию динамического массива
{                       // указателей на next вершины
    Node *node = (Node *) malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Not enough memory\n");
        exit(0);
    }
    node->letter = 0x1f;
    Node **children = (Node **) malloc(sizeof(Node *));
    if (children == NULL)
    {
        printf("Not enough memory\n");
        exit(0);
    }
    node->children = children;
    node->size_nodes_arr = 1U;
    children[0] = NULL;
    return node;
}

void free_trie(Node *root)
{
    if (!root)
        return;

    for (unsigned short i = 0; i < root->size_nodes_arr; ++i)
    {
        if (root->children[i])
            free_trie(root->children[i]);
    }

    free(root->children); // Освобождаем массив детей
    free(root);           // Освобождаем сам узел
}

Node *insert(Node *root, char let, int *cnt)
{
    Node* curr = root;
    unsigned short index = let - 'a';

    int len_nodes_arr = curr->size_nodes_arr;
    int i = 0;
    for (; i < len_nodes_arr; i++)
    {
        if (curr->children[i] && (curr->children[i])->letter == index)
        {
            curr = curr->children[i];
            break;
        }
    }

    if (i == len_nodes_arr)
    {
        if (curr->children[i - 1] == NULL)
        {
            curr->children[i - 1] = create_node();
            curr = curr->children[i - 1];
        }
        else
        {
            Node **new_children = (Node **) realloc(curr->children, (curr->size_nodes_arr + 1) * sizeof(Node *));
            if (new_children == NULL)
            {
                printf("Not enough memory\n");
                exit(0);
            }
            curr->children = new_children;
            curr->size_nodes_arr++;
            curr->children[i] = create_node();
            curr = curr->children[i];
        }
    }

    *cnt += curr->letter == 0x1f;
    curr->letter = index;
    return curr;
}

int count_unique(char *str)
{
    Node* root = create_node();
    short length = strlen(str);
    int cnt = 0;

    for (short i = 0; i < length; i++)
    {
        Node *child = insert(root, str[i], &cnt);
        for (short j = i + 1; j < length; j++)
        {
            child = insert(child, str[j], &cnt);
        }
    }

    free_trie(root);
    return cnt;
}

int main(void)
{
    char input[MAX_LEN + 1];
    scanf("%s", input);
    int result = count_unique(input) + 1;
    printf("%d\n", result);


    return 0;
}
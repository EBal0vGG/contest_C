#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 26
#define MAX_LEN 2000

typedef struct Node
{
    struct Node *children[ALPHABET_SIZE];
} Node;

Node *create_node(void) __attribute__((optimize("-O3")));

Node *create_node(void)
{
    Node *node = (Node *) malloc(sizeof(Node));
    if (node == NULL)
    {
        printf("Not enough memory\n");
        exit(0);
    }
    for (int i = 0; i < ALPHABET_SIZE; i++)
    {
        node->children[i] = NULL;
    }
    return node;
}

void free_trie(Node *root)
{
    if (root == NULL) return;
    for (int i = 0; i < ALPHABET_SIZE; i++)
    {
        free_trie(root->children[i]);
    }
    free(root);
}

Node *insert(Node *root, char let, int *cnt)
{
    Node* curr = root;

    short index = let - 'a';
    if (curr->children[index] == NULL)
    {
        curr->children[index] = create_node();
        *cnt += 1;
    }
    curr = curr->children[index];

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
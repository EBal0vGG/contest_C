#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node {
    struct node *left;
    struct node *right;
    int key, data;
    int priority;
} Node;

Node *root = NULL;

void split(Node *tree, int key, Node **left, Node **right) {
    if (tree == NULL) {
        *left = NULL;
        *right = NULL;
    } else if (tree->key < key) {
        split(tree->right, key, &tree->right, right);
        *left = tree;
    } else {
        split(tree->left, key, left, &tree->left);
        *right = tree;
    }
}

Node *merge(Node *left, Node *right) {
    if (left == NULL)
        return right;
    if (right == NULL)
        return left;

    if (left->priority > right->priority) {
        left->right = merge(left->right, right);
        return left;
    } else {
        right->left = merge(left, right->left);
        return right;
    }
}

Node *search(int key)
{
    Node *current = root;
    while (current != NULL && current->key != key)
    {
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }
    return current;
}

void insert(int key, int data) {
    Node *existing_node = search(key);

    if (existing_node != NULL) {
        existing_node->data = data;
    } else {
        Node *new_node = malloc(sizeof(Node));
        new_node->key = key;
        new_node->data = data;
        new_node->priority = rand();
        new_node->left = NULL;
        new_node->right = NULL;

        Node *left, *right;
        split(root, key, &left, &right);
        root = merge(merge(left, new_node), right);
    }
}

void remove_node(int key) {
    Node *left, *middle, *right;
    split(root, key, &left, &middle);
    split(middle, key + 1, &middle, &right);
    free(middle); // Освобождаем память для удаленного узла
    root = merge(left, right);
}

int main(void) {
    srand(time(NULL)); // Инициализация генератора случайных чисел

    char operation;
    int key, data;

    // Чтение команд до тех пор, пока не встретится 'F'
    while (scanf(" %c", &operation) != EOF && operation != 'F')
    {
        switch(operation)
        {
            case 'A': // Добавление/Обновление
                scanf("%d %d", &key, &data);
                insert(key, data);
                break;
            case 'D': // Удаление
                scanf("%d", &key);
                remove_node(key);
                break;
            case 'S': // Поиск
                scanf("%d", &key);
                Node* found = search(key);
                if (found != NULL)
                    printf("%d %d\n", found->key, found->data);
                break;
            default:
                break;
        }
    }

    return 0;
}
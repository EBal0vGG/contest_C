#include <stdio.h>
#include <stdlib.h>

// Структура узла дерева
typedef struct Node
{
    int key;
    int data;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct Tree
{
    Node *root;
} Tree;

// Функция создания нового узла
Node *create_node(int key, int data)
{
    Node *node = (Node *) malloc(sizeof(Node));
    if (node == NULL)
    {
        fprintf(stderr, "Ошибка выделения памяти\n");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Функция вставки нового узла в дерево
void insert(Tree *tree, int key, int data)
{
    // Если корень пуст, создаем новый узел
    if (tree->root == NULL)
    {
        tree->root = create_node(key, data);
        return;
    }

    // Иначе ищем подходящее место для вставки
    Node *current = tree->root;
    while (current != NULL)
    {
        if (key < current->key)
        {
            if (current->left == NULL)
            {
                current->left = create_node(key, data);
                break;
            } else
            {
                current = current->left;
            }
        } else if (key > current->key)
        {
            if (current->right == NULL)
            {
                current->right = create_node(key, data);
                break;
            } else
            {
                current = current->right;
            }
        } else
        // Обновляем данные существующего узла
        {
            current->data = data;
            break;
        }
    }
}

// Функция поиска узла по ключу
Node *search(Tree *tree, int key)
{
    Node *current = tree->root;
    while (current != NULL && current->key != key)
    {
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }
    return current;
}

// Функция выделения памяти под дерево
Tree *allocate_tree(void)
{
    Tree *tree = (Tree *) malloc(sizeof(Tree));
    tree->root = NULL;
    return tree;
}

// Функция освобождения памяти под дерево
void free_tree(Node *root) {
    if (root != NULL)
    {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

// Функция поиска минимального узла в поддереве
Node *find_minimum(Node *root)
{
    Node *current = root;
    while (current->left != NULL)
    {
        current = current->left;
    }
    return current;
}

// Функция удаления узла из дерева
void delete_node(Node *root, int key)
{
    if (root == NULL) return;

    // Находим узел для удаления
    Node *parent = NULL;
    Node *current = root;
    while (current != NULL && current->key != key)
    {
        parent = current;
        if (key < current->key)
            current = current->left;
        else
            current = current->right;
    }

    // Если узел не найден, ничего не делаем
    if (current == NULL) return;

    // Случай 1: узел является листом
    if (current->left == NULL && current->right == NULL)
    {
        if (parent != NULL)
        {
            if (parent->left == current)
                parent->left = NULL;
            else
                parent->right = NULL;
        } else
        {
            root = NULL;
        }
        free(current);
    }
    // Случай 2: у узла есть только левый потомок
    else if (current->right == NULL)
    {
        if (parent != NULL)
        {
            if (parent->left == current)
                parent->left = current->left;
            else
                parent->right = current->left;
        } else
        {
            root = current->left;
        }
        free(current);
    }
    // Случай 3: у узла есть только правый потомок
    else if (current->left == NULL)
    {
        if (parent != NULL)
        {
            if (parent->left == current)
                parent->left = current->right;
            else
                parent->right = current->right;
        } else
        {
            root = current->right;
        }
        free(current);
    }
    // Случай 4: у узла два потомка
    else
    {
        // Найдем минимальный элемент в правом поддереве
        Node *successor = find_minimum(current->right);

        // Копируем данные преемника в текущий узел
        current->key = successor->key;
        current->data = successor->data;

        // Рекурсивно удаляем преемник
        delete_node(current->right, successor->key);
    }
}

void pre_order_traversal(Node *root)
{
    if (root != NULL)
    {
        // Посещаем корневой узел
        printf("%d ", root->key);

        // РЕКУРСИЯ: обходим левое поддерево
        pre_order_traversal(root->left);

        // РЕКУРСИЯ: обходим правое поддерево
        pre_order_traversal(root->right);
    }
}

int main(void)
{
    char operation;
    int key, data;
    Tree *tree = allocate_tree();

    // Чтение команд до тех пор, пока не встретится 'F'
    while (scanf(" %c", &operation) != EOF && operation != 'F')
    {
        switch(operation)
        {
            case 'A': // Добавление/Обновление
                scanf("%d %d", &key, &data);
                insert(tree, key, data);
                break;
            case 'D': // Удаление
                scanf("%d", &key);
                delete_node(tree->root, key);
                break;
            case 'S': // Поиск
                scanf("%d", &key);
                Node* found = search(tree, key);
                if (found != NULL)
                    printf("%d %d\n", found->key, found->data);
                break;
            default:
                break;
        }
    }

    // Освобождаем память под дерево
    free_tree(tree->root);

    return 0;
}
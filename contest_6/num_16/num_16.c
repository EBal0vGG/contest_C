#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Добавляем библиотеку для работы с временем

typedef struct Node {
    long data;
    int number;
    struct Node* next;
    struct Node* prev;
} Node;

typedef struct DoublyLinkedList {
    Node* head;
    Node* tail;
} DoublyLinkedList;

Node* createNode(long new_data, int number) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = new_data;
    new_node->number = number;
    new_node->next = NULL;
    new_node->prev = NULL;
    return new_node;
}

DoublyLinkedList* createList(void) {
    DoublyLinkedList* list = (DoublyLinkedList*)malloc(sizeof(DoublyLinkedList));
    list->head = NULL;
    list->tail = NULL;
    return list;
}

void append(DoublyLinkedList* list, long new_data, int number) {
    Node* new_node = createNode(new_data, number);
    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        new_node->prev = list->tail;
        list->tail = new_node;
    }
}

void freeList(DoublyLinkedList* list) {
    Node* current = list->head;
    Node* temp;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    free(list);
}

void kings_move(Node* one, Node* two) {
    long temp_data = one->data;
    int temp_number = one->number;
    one->data = two->data;
    one->number = two->number;
    two->data = temp_data;
    two->number = temp_number;
}

void quick_sort(Node* left_element, Node* right_element) {
    if (left_element == NULL || right_element == NULL || left_element == right_element || left_element == right_element->next) {
        return;
    }
    Node* pivot = right_element;
    Node* i = left_element->prev;
    Node* j = left_element;
    while (j != pivot) {
        if (j->data < pivot->data) {
            if (i == NULL) {
                i = left_element;
            } 
            else {
                i = i->next;
            }
            kings_move(i, j);
        }
        j = j->next;
    }
    if (i == NULL) {
        i = left_element;
    } 
    else {
        i = i->next;
    }
    kings_move(i, pivot);
    quick_sort(left_element, i->prev);
    quick_sort(i->next, right_element);
}

int main(void) {
    DoublyLinkedList* list = createList();
    FILE* file_input = fopen("input.txt", "r");
    FILE* file_output = fopen("output.txt", "w");
    
    if (file_input == NULL) {
        fprintf(stderr, "Error opening \"input.txt\".\n");
        exit(1);
    }
    if (file_output == NULL) {
        fprintf(stderr, "Error opening \"output.txt\".\n");
        fclose(file_input);
        exit(1);
    }

    long x;
    int check = fscanf(file_input, "%ld", &x);
    int length = 0;
    while (check == 1) {
        append(list, x, length);
        length += 1;
        check = fscanf(file_input, "%ld", &x);
    }

    if (length > 0) {
        // Засекаем время начала сортировки
        clock_t start_time = clock();
        
        quick_sort(list->head, list->tail);
        
        // Засекаем время окончания сортировки
        clock_t end_time = clock();
        
        // Вычисляем и выводим время выполнения
        double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
        printf("Время выполнения сортировки: %f секунд\n", time_taken);
    }

    Node* current = list->head;
    while (current != NULL) {
        fprintf(file_output, "%ld ", current->data);
        current = current->next;
    }

    freeList(list);
    fclose(file_input);
    fclose(file_output);
    return 0;
}

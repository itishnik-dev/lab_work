#ifndef DEQUE_H
#define DEQUE_H
typedef struct deque_node deque_node;

typedef struct deque_node {
    int value;
    deque_node *prev;
    deque_node *next;
} deque_node;

typedef struct deque {
    int len;
    deque_node *head;
    deque_node *tail;
} deque;

// Создание узла
deque_node *create_node(int value);

// Удаление элементов
deque_node *pop_tail(deque *deque);
deque_node *pop_head(deque *deque);

//Очистка дека
void free_deque(deque *deque);

// Добавление элементов
void push_tail(deque *deque, deque_node *obj);
void push_head(deque *deque, deque_node *obj);

// Вывод дека
void print_deque(deque *deque);



#endif
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>



typedef struct deque_node deque_node;

typedef struct deque_node {
    int value;
    deque_node *prev;
    deque_node *next;
} deque_node;


typedef struct deque {
    deque_node *head;
    deque_node *tail;
} deque;



// typedef enum {
//     DEQUE_OK = 0,
//     DEQUE_EMPTY,
//     DEQUE_MEMORY_ERROR,
//     DEQUE_INVALID_ARGUMENT
// } DequeStatus;


deque_node *pop_tail(deque *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return NULL
    }
    deque_node *temp_node = deque->tail;
    deque->tail = temp_node->prev;
    return temp_node;
}
deque_node *pop_head(deque *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return NULL
    }
    deque_node *temp_node = deque->head;
    deque->head = temp_node->next;
    return temp_node;
}
void push_tail(deque *deque, deque_node *obj)
{
    deque->tail->next = obj;
    deque->tail = obj;
}
void push_head(deque *deque, deque_node *obj)
{
    deque->head->prev = obj;
    deque->head = obj;
}
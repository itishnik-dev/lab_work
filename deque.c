#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "deque.h"

// typedef enum {
//     DEQUE_OK = 0,
//     DEQUE_EMPTY,
//     DEQUE_MEMORY_ERROR,
//     DEQUE_INVALID_ARGUMENT
// } DequeStatus;
deque_node *create_node(int value)
{
    deque_node *node = malloc(sizeof(deque_node));
    if (node == NULL)
    {
        return NULL;
    }
    node->value = value;
    node->next = NULL;
    node->prev = NULL;

    return node;
}

deque_node *pop_tail(deque *deque)
{
    if (deque == NULL || deque->tail == NULL)
    {
        return NULL;
    }
    deque_node *temp_node = deque->tail;
    deque->tail = temp_node->prev;
    if (deque->tail != NULL)
        {
            deque->tail->next = NULL;
        }
    else
    {
        deque->head = NULL;
    }
    deque->len--;
    temp_node->prev = NULL;
    return temp_node;
}
deque_node *pop_head(deque *deque)
{
    if (deque == NULL || deque->head == NULL)
    {
        return NULL;
    }
    deque_node *temp_node = deque->head;
    deque->head = temp_node->next;
    if (deque->head != NULL)
        {
            deque->head->prev = NULL;
        }
    else
    {
        deque->tail = NULL;
    }
    deque->len--;
    temp_node->next = NULL;
    return temp_node;
}
void push_tail(deque *deque, deque_node *obj)
{   
    if (deque == 0||obj == NULL)
    {
        return;
    }
    if (deque->len==0)
    {
        deque->tail = obj;
        deque->head = obj;
        obj->prev = NULL;
        obj->next = NULL;
    } else {
        obj->prev = deque->tail;
        obj->next = NULL;
        deque->tail->next = obj;
        deque->tail = obj;

        
    }

    deque->len++;
}
void push_head(deque *deque, deque_node *obj)
{
    if (deque == NULL || obj == NULL)
    {
        return;
    }

    if (deque->head == NULL)
    {
        deque->head = obj;
        deque->tail = obj;
        obj->prev = NULL;
        obj->next = NULL;
    }
    else
    {
        obj->prev = NULL;
        obj->next = deque->head;
        deque->head->prev = obj;
        deque->head = obj;
    }

    deque->len++;
}

void print_deque(deque *deque)
{
    if (deque == NULL || deque->len == 0)
    {
        puts("Дек пуст");
        return;
    }
    for (int i = 0; i < deque->len; i++)
    {
        deque_node *temp_deque = pop_head(deque);
        printf("%d ", temp_deque->value);
        push_tail(deque, temp_deque);
        
    }
    puts("");
}

void free_deque(deque *deque)
{
    if (deque == NULL)
    {
        return;
    }
    while (deque->head != NULL)
    {
        free(pop_head(deque));
    }
}
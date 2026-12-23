#include "deque.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>


void bubble_sort(deque *deque)
{
    if (deque == NULL || deque->len < 2)
    {
        return;
    }

    int size = deque->len;

    // каждый проход переносит очередной максимум на своё место
    for (int count = size; count > 1; count--)
    {
        deque_node *carry = pop_head(deque);

        // сравниваем первые count элементов
        for (int i = 0; i < count - 1; i++)
        {
            deque_node *next = pop_head(deque);
            if (carry->value > next->value)
            {
                push_tail(deque, next);
            }
            else
            {
                push_tail(deque, carry);
                carry = next;
            }
        }
        push_tail(deque, carry);

        // прокручиваем уже отсортированные элементы
        for (int i = 0; i < size - count; i++)
        {
            push_tail(deque, pop_head(deque));
        }
    }
}
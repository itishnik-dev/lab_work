#include "deque.h"
#include "sort.h"
#include <stddef.h>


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


void rotate(deque *deque, int steps) {
    if (deque == NULL || deque->len == 0) 
    {
        return;
    }

    while (steps > 0) {   // голова -> хвост
        push_tail(deque, pop_head(deque));
        steps--;
    }

    while (steps < 0) {   // хвост -> голова
        push_head(deque, pop_tail(deque));
        steps++;
    }
}


deque_node * get_node(deque *deque, int index)
{
    if (deque== NULL || index < 0 || index > deque->len-1)
    {
        return NULL;
    }
    rotate(deque, index);
    deque_node *temp_node = pop_head(deque);
    push_head(deque, temp_node);
    rotate(deque, -index);
    return temp_node;
}

void swap_nodes(deque *deque, int i, int j)
{
    if (deque == NULL || i < 0 || i >= j || j >= deque->len)
    {
    return;
    }
    rotate(deque, i);
    deque_node *first = pop_head(deque);
    rotate(deque, j - i - 1);
    deque_node *second = pop_head(deque);
    push_head(deque, first);
    rotate(deque, -(j - i - 1));
    push_head(deque, second);
    rotate(deque, -i);
}
void sift_down(deque * deque, int i , int heap_size) 
{
    while (1)
    {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < heap_size && 
            get_node(deque, left)->value > get_node(deque, largest)->value)
            {
                largest = left;
            }
        if (right < heap_size && 
            get_node(deque, right)->value > get_node(deque, largest)->value)
            {
                largest = right;
            }

            if (largest == i)
            {
                break;
            }
            swap_nodes(deque, i, largest);
            i = largest;
    }

}

void heap_sort(deque *deq)
{
    int k = 0;
    deque *dop;
    while (deq->head != NULL)
    {
        push_head(dop, pop_head(deq));
        k++;
    }
    if (deq == NULL || k < 2)
    {
        return;                          // сортировать нечего
    }
    

    // Этап 1: строим кучу, максимум попадает в голову
    for (int i = k / 2 - 1; i >= 0; i--)
    {
        sift_down(deq, i, k);
    }

    // Этап 2: переносим максимумы в конец
    for (int end = k - 1; end > 0; end--)
    {
        swap_nodes(deq, 0, end);       // максимум встаёт на позицию end
        sift_down(deq, 0, end);        // новый максимум поднимается в голову
    }
}
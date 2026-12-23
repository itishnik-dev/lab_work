#include "deque.h"
#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "sort.h"


int main(void)
{
    deque my_deque = {.len = 0, .head = NULL, .tail = NULL};
    int values[] = {5, -2, 3, 3, 1};

    for (int i = 0; i < 5; i++)
    {
        push_tail(&my_deque, create_node(values[i]));
    }

    print_deque(&my_deque);   // 5 -2 3 3 1
    bubble_sort(&my_deque);
    print_deque(&my_deque);   // -2 1 3 3 5

    free_deque(&my_deque);
    return 0;
}
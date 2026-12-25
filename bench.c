#include <stdio.h>
#include <time.h>
#include "bench.h"
#include "sort.h"

int read_numbers(char *name, deque *deque)
{
    FILE *file = fopen(name, "r");
    if (file == NULL)
    {
        return 0;
    }

    int value;
    int result;
    while ((result = fscanf(file, "%d", &value)) == 1)
    {
        push_tail(deque, create_node(value));
    }
    fclose(file);

    return result == EOF && deque->len > 0;   // 0, если встретился мусор
}

int measure_file(char *name, int *size, double *bubble_ms, double *heap_ms)
{
    deque first = {0};
    deque second = {0};
    int ok = read_numbers(name, &first) && read_numbers(name, &second);

    if (ok)
    {
        *size = first.len;

        clock_t start = clock();
        bubble_sort(&first);
        *bubble_ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;

        start = clock();
        heap_sort(&second);
        *heap_ms = 1000.0 * (clock() - start) / CLOCKS_PER_SEC;
    }

    free_deque(&first);
    free_deque(&second);
    return ok;
}

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include "input.h"
#include "sort.h"

int parse_line(char *line, deque *deque)
{
    if (line == NULL || deque == NULL)
    {
        return 0;
    }
    
    char *current = line;

    while (1)
    {
        while (isspace((unsigned char)*current))    // пропускаем пробелы
        {
            current++;
        }
        if (*current == '\0')                       // строка кончилась
        {
            break;
        }

        char *end;
        errno = 0;
        long value = strtol(current, &end, 10);     // читаем число

        if (end == current ||                       // это не число
            (*end != '\0' && !isspace((unsigned char)*end)) ||  // вроде 12abc
            errno == ERANGE || value < INT_MIN || value > INT_MAX)
        {
            return 0;
        }

        push_tail(deque, create_node((int)value));
        current = end;                              // идём дальше
    }

    return deque->len > 0;
}

void write_deque(FILE *file, deque *deque)
{
    if (file == NULL || deque == NULL)
    {
        return;
    }

    for (int i = 0; i < deque->len; i++)
    {
        deque_node *node = pop_head(deque);
        fprintf(file, "%d ", node->value);
        push_tail(deque, node);
    }
    fprintf(file, "\n");
}


int read_file(char *name, deque *source, deque *sorted)
{
    if (name == NULL || source == NULL || sorted == NULL)
    {
        return 0;
    }

    FILE *file = fopen(name, "r");
    if (file == NULL)
    {
        return 0;                       // файла нет или он недоступен
    }

    char line[4096];
    int ok = fgets(line, sizeof(line), file) != NULL   // 1-я строка
             && parse_line(line, source)               // исходный ряд
             && fgets(line, sizeof(line), file) != NULL // 2-я строка
             && parse_line(line, sorted);              // отсортированный

    fclose(file);
    return ok;
}


int sort_and_save(char *name, deque *deque)
{
    FILE *file = fopen(name, "w");
    if (file == NULL)
    {
        return 0;
    }

    write_deque(file, deque);    // исходный ряд
    bubble_sort(deque);
    write_deque(file, deque);    // отсортированный

    return fclose(file) == 0;
}
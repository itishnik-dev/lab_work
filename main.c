#include <stdio.h>
#include <string.h>
#include "deque.h"
#include "input.h"

int main(int argc, char *argv[])
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        deque source = {0};
        deque sorted = {0};

        if (read_file(argv[2], &source, &sorted))
        {
            printf("Исходный ряд: ");
            print_deque(&source);
            printf("Отсортированный ряд: ");
            print_deque(&sorted);
        }
        else
        {
            printf("Не удалось прочитать файл %s\n", argv[2]);
        }

        free_deque(&source);
        free_deque(&sorted);
        return 0;
    }

    printf("Использование: %s --file имя_файла\n", argv[0]);
    return 0;
}
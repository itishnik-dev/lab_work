#include <stdio.h>
#include <string.h>
#include "deque.h"
#include "input.h"
#include "bench.h"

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

    if (argc == 2 && strcmp(argv[1], "-g") == 0)
    {
        char *files[] = {
            "data/n10000.txt",  "data/n20000.txt",  "data/n40000.txt",
            "data/n60000.txt",  "data/n80000.txt",  "data/n100000.txt",
            "data/n125000.txt", "data/n150000.txt", "data/n175000.txt",
            "data/n200000.txt"
        };

        printf("n;bubble_ms;heap_ms\n");
        for (int i = 0; i < 10; i++)
        {
            int size;
            double bubble_ms, heap_ms;
            if (measure_file(files[i], &size, &bubble_ms, &heap_ms))
            {
                printf("%d;%.0f;%.0f\n", size, bubble_ms, heap_ms);
            }
            else
            {
                printf("Не удалось прочитать %s\n", files[i]);
            }
            fflush(stdout);
        }
        return 0;
    }

    if (argc > 1)
    {
        printf("Использование: %s [--file имя_файла | -g]\n", argv[0]);
        return 1;
    }

    char line[4096];
    while (1)
    {
        printf("Введите числа через пробел: ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            break;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
            printf("Слишком длинная строка\n");
            continue;
        }

        deque d = {0};
        if (!parse_line(line, &d))
        {
            printf("Ошибка ввода\n");
            free_deque(&d);
            continue;
        }

        printf("Исходный ряд: ");
        print_deque(&d);
        if (sort_and_save("data.txt", &d))
        {
            printf("Отсортированный ряд: ");
            print_deque(&d);
        }
        else
        {
            printf("Не удалось записать файл\n");
        }
        free_deque(&d);

        printf("Повторить? (1 - да, другое - нет): ");
        if (fgets(line, sizeof(line), stdin) == NULL || strcmp(line, "1\n") != 0)
        {
            break;
        }
    }
    return 0;
}
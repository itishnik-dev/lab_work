#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "deque.h"

int parse_line(char *line, deque *deque);
void write_deque(FILE *file, deque *deque);
int read_file(char *name, deque *source, deque *sorted);
int sort_and_save(char *name, deque *deque);
#endif
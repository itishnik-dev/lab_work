#ifndef BENCH_H
#define BENCH_H
#include "deque.h"

int read_numbers(char *name, deque *deque);
int measure_file(char *name, int *size, double *bubble_ms, double *heap_ms);

#endif

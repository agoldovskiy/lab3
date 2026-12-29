#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include "deque.h"

int is_txt(char *name);
int read_numbers(FILE *file, deque *d, int line);
void print_numbers(FILE *file, deque *d);
void copy(deque *from, deque *to);
int show_file(char *name);

#endif

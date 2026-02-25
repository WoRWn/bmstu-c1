#ifndef FILEOP_H
#define FILEOP_H
#include <stdio.h>

size_t freadline(FILE *file, char *line, size_t n);
void fread_nums(FILE *file, int *arr);

#endif

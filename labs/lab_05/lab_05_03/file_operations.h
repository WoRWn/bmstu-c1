#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H
#include <stdio.h>

void print_file(char *filename, int *exit_code);
void create_file(char *filename, size_t count);
void sort_file(char *filename, int *exit_code);
void import_file(char *txt_filename, char *bin_filename, int *exit_code);
void export_file(char *bin_filename, char *txt_filename, int *exit_code);

#endif

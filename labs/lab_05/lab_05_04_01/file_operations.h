#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H
#include <stdio.h>

void filter_file(char *filename, int *exit_code);
void sort_file(char *filename, int *exit_code);
void filter_new_file(char *src_filename, char *dst_filename, char *substr, int *exit_code);
void import_file(char *txt_filename, char *bin_filename, int *exit_code);
void export_file(char *bin_filename, char *txt_filename, int *exit_code);
size_t calc_file_size(FILE *file);
size_t readline(FILE *file, char *line, size_t n);

#endif

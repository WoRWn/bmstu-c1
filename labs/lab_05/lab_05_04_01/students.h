#ifndef STUDENTS_H
#define STUDENTS_H
#include "defines.h"
#include <stdio.h>

size_t filter_students_by_surname(FILE *src_file, FILE *dst_file, char *substr);
void filter_students_by_avg(FILE *file, double avg);
double calc_avg(FILE *file);
void sort_students(FILE *file);
int scan_student(FILE *file, student_t *student);
void print_students(FILE *file);

#endif

#define _POSIX_C_SOURCE 200809L
#include "students.h"
#include "defines.h"
#include "file_operations.h"
#include <stdbool.h>
#include <string.h>
#include <unistd.h>

static double calc_student_avg(student_t student);
static student_t get_student_by_pos(FILE *file, size_t pos);
static void put_student_by_pos(FILE *file, student_t student, size_t pos);
static bool is_correct_student_order(student_t student_1, student_t student_2);
static int read_student_grades(FILE *file, unsigned *grades);

size_t filter_students_by_surname(FILE *src_file, FILE *dst_file, char *substr)
{
    size_t n = calc_file_size(src_file) / STUDENT_SIZE;
    size_t j = 0;
    for (size_t i = 0; i < n; i++)
    {
        student_t student = get_student_by_pos(src_file, i);
        if (strncmp(student.surname, substr, strlen(substr)) == 0)
            put_student_by_pos(dst_file, student, j++);
    }
    return j;
}

void filter_students_by_avg(FILE *file, double avg)
{
    size_t n = calc_file_size(file) / STUDENT_SIZE;
    student_t student;
    size_t j = 0;
    for (size_t i = 0; i < n; i++)
    {
        student = get_student_by_pos(file, i);
        if (calc_student_avg(student) >= avg)
            put_student_by_pos(file, student, j++);
    }
    ftruncate(fileno(file), j * STUDENT_SIZE);
}

int scan_student(FILE *file, student_t *student)
{
    return readline(file, student->surname, SURNAME_LEN + 1) && readline(file, student->name, NAME_LEN + 1) && read_student_grades(file, student->grades);
}

double calc_avg(FILE *file)
{
    size_t n = calc_file_size(file) / STUDENT_SIZE;
    size_t student_cnt = 0;
    double grades_avg_sum = 0;
    for (size_t i = 0; i < n; i++)
    {
        student_t student = get_student_by_pos(file, i);
        grades_avg_sum += calc_student_avg(student);
        student_cnt++;
    }
    return grades_avg_sum / student_cnt;
}

void sort_students(FILE *file)
{
    size_t n = calc_file_size(file) / STUDENT_SIZE;
    bool is_swapped = true;
    for (size_t i = 0; i < n && is_swapped; i++)
    {
        is_swapped = false;
        for (size_t j = 0; j < n - i - 1; j++)
        {
            student_t student_1 = get_student_by_pos(file, j);
            student_t student_2 = get_student_by_pos(file, j + 1);
            if (!is_correct_student_order(student_1, student_2))
            {
                put_student_by_pos(file, student_2, j);
                put_student_by_pos(file, student_1, j + 1);
                is_swapped = true;
            }
        }
    }
}

void print_students(FILE *file)
{
    size_t n = calc_file_size(file) / STUDENT_SIZE;
    for (size_t i = 0; i < n; i++)
    {
        student_t student;
        fread(&student, STUDENT_SIZE, 1, file);
        printf("%s\n", student.surname);
        printf("%s\n", student.name);
        for (size_t j = 0; j < GRADES_CNT; j++)
            printf("%u ", student.grades[j]);
        printf("\n");
    }
}

double calc_student_avg(student_t student)
{
    double grades_sum = 0;
    for (size_t i = 0; i < GRADES_CNT; i++)
        grades_sum += student.grades[i];
    return grades_sum / GRADES_CNT;
}

student_t get_student_by_pos(FILE *file, size_t pos)
{
    fseek(file, pos * STUDENT_SIZE, SEEK_SET);
    student_t student;
    fread(&student, STUDENT_SIZE, 1, file);
    return student;
}

void put_student_by_pos(FILE *file, student_t student, size_t pos)
{
    fseek(file, pos * STUDENT_SIZE, SEEK_SET);
    fwrite(&student, STUDENT_SIZE, 1, file);
}

bool is_correct_student_order(student_t student_1, student_t student_2)
{
    int surname_order = strcmp(student_1.surname, student_2.surname);
    int name_order = strcmp(student_1.name, student_2.name);
    return (surname_order == 0 && name_order <= 0) || surname_order < 0;
}

int read_student_grades(FILE *file, unsigned *grades)
{
    int check = 0;
    for (size_t i = 0; i < GRADES_CNT; i++)
        if (fscanf(file, "%u", grades + i) == 1)
            check++;
    fgetc(file);
    return check == GRADES_CNT;
}

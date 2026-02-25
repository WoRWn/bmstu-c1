#include "file_operations.h"
#include "defines.h"
#include "students.h"
#include <stdbool.h>
#include <string.h>

void filter_new_file(char *src_filename, char *dst_filename, char *substr, int *exit_code)
{
    FILE *src_file = fopen(src_filename, "rb");
    if (src_file == NULL)
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else if (calc_file_size(src_file) == 0)
    {
        *exit_code = INVALID_DATA_EXIT_CODE;
        fclose(src_file);
    }
    else
    {
        FILE *dst_file = fopen(dst_filename, "wb");
        if (dst_file == NULL)
            *exit_code = FILE_NOT_CREATED_EXIT_CODE;
        else
        {
            size_t cnt = filter_students_by_surname(src_file, dst_file, substr);
            fclose(dst_file);
            if (cnt == 0)
                *exit_code = EMPTY_CREATED_FILE_EXIT_CODE;
        }
        fclose(src_file);
    }
}

void filter_file(char *filename, int *exit_code)
{
    FILE *file = fopen(filename, "rb+");
    if (file == NULL)
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else if (calc_file_size(file) == 0)
    {
        *exit_code = INVALID_DATA_EXIT_CODE;
        fclose(file);
    }
    else
    {
        double grades_avg = calc_avg(file);
        filter_students_by_avg(file, grades_avg);
        fclose(file);
    }
}

void sort_file(char *filename, int *exit_code)
{
    FILE *file = fopen(filename, "rb+");
    if (file == NULL)
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else if (calc_file_size(file) == 0)
    {
        *exit_code = INVALID_DATA_EXIT_CODE;
        fclose(file);
    }
    else
    {
        sort_students(file);
        print_students(file);
        fclose(file);
    }
}

void import_file(char *txt_filename, char *bin_filename, int *exit_code)
{
    FILE *txt_file = fopen(txt_filename, "rt");
    if (txt_file == NULL)
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else
    {
        FILE *bin_file = fopen(bin_filename, "wb");
        if (bin_file == NULL)
            *exit_code = FILE_NOT_CREATED_EXIT_CODE;
        else
        {
            student_t student;
            while (scan_student(txt_file, &student) == 1)
                fwrite(&student, STUDENT_SIZE, 1, bin_file);
            fclose(bin_file);
        }
        fclose(txt_file);
    }
}

void export_file(char *bin_filename, char *txt_filename, int *exit_code)
{
    FILE *bin_file = fopen(bin_filename, "rb");
    if (bin_file == NULL)
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else
    {
        FILE *txt_file = fopen(txt_filename, "wt");
        if (txt_file == NULL)
            *exit_code = FILE_NOT_CREATED_EXIT_CODE;
        else
        {
            size_t n = calc_file_size(bin_file) / STUDENT_SIZE;
            for (size_t i = 0; i < n; i++)
            {
                student_t student;
                fread(&student, STUDENT_SIZE, 1, bin_file);
                fprintf(txt_file, "%s\n%s\n", student.surname, student.name);
                for (size_t j = 0; j < GRADES_CNT; j++)
                    fprintf(txt_file, "%u ", student.grades[j]);
                fprintf(txt_file, "\n");
            }
            fclose(txt_file);
        }
        fclose(bin_file);
    }
}

size_t calc_file_size(FILE *file)
{
    fseek(file, 0, SEEK_END);
    size_t n = ftell(file);
    fseek(file, 0, SEEK_SET);
    return n;
}

size_t readline(FILE *file, char *line, size_t n)
{
    int ch;
    size_t i = 0;
    while ((ch = fgetc(file)) != '\n' && ch != EOF && i < n - 1)
        line[i++] = (char)ch;
    line[i] = '\0';
    return i;
}

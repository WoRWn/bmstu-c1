#include "file_operations.h"
#include "defines.h"
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

static void sort_file_nums(FILE *file);
static size_t calc_file_len(FILE *file);
static int get_number_by_pos(FILE *file, size_t pos);
static void put_number_by_pos(FILE *file, int number, size_t pos);
static bool is_file_valid(FILE *file);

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
            int num;
            while (fscanf(txt_file, "%d", &num) == 1)
                fwrite(&num, sizeof(int), 1, bin_file);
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
            int num;
            while (fread(&num, sizeof(int), 1, bin_file))
                fprintf(txt_file, "%d ", num);
            fclose(txt_file);
        }
        fclose(bin_file);
    }
}

void print_file(char *filename, int *exit_code)
{
    FILE *file = fopen(filename, "rb");
    if (file == NULL || !is_file_valid(file))
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else
    {
        int num;
        while (fread(&num, sizeof(int), 1, file))
            printf("%d ", num);
        printf("\n");
        fclose(file);
    }
}

void create_file(char *filename, size_t count)
{
    FILE *file = fopen(filename, "wb");
    srand(time(NULL));
    for (size_t i = 0; i < count; i++)
    {
        int num = rand() % 100;
        fwrite(&num, sizeof(int), 1, file);
    }
    fclose(file);
}

void sort_file(char *filename, int *exit_code)
{
    FILE *file = fopen(filename, "r+b");
    if (file == NULL || !is_file_valid(file))
        *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    else
    {
        sort_file_nums(file);
        fclose(file);
    }
}

void sort_file_nums(FILE *file)
{
    size_t n = calc_file_len(file);
    bool is_swapped = true;
    for (size_t i = 0; i < n && is_swapped; i++)
    {
        is_swapped = false;
        for (size_t j = 0; j < n - i - 1; j++)
        {
            int num1 = get_number_by_pos(file, j);
            int num2 = get_number_by_pos(file, j + 1);
            if (num1 > num2)
            {
                put_number_by_pos(file, num2, j);
                put_number_by_pos(file, num1, j + 1);
                is_swapped = true;
            }
        }
    }
}

size_t calc_file_len(FILE *file)
{
    fseek(file, 0, SEEK_END);
    size_t n = ftell(file) / sizeof(int);
    fseek(file, 0, SEEK_SET);
    return n;
}

int get_number_by_pos(FILE *file, size_t pos)
{
    fseek(file, pos * sizeof(int), SEEK_SET);
    int number;
    fread(&number, sizeof(int), 1, file);
    return number;
}

void put_number_by_pos(FILE *file, int number, size_t pos)
{
    fseek(file, pos * sizeof(int), SEEK_SET);
    fwrite(&number, sizeof(int), 1, file);
}

bool is_file_valid(FILE *file)
{
    int num;
    bool flag = true;
    if (fread(&num, sizeof(int), 1, file) != 1)
        flag = false;
    fseek(file, 0, SEEK_SET);
    return flag;
}

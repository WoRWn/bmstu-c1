#include "fileop.h"
#include "defines.h"

size_t freadline(FILE *file, char *line, size_t n)
{
    int ch;
    size_t i = 0;
    while ((ch = fgetc(file)) != '\n' && ch != EOF)
        if (i < n - 1)
            line[i] = (char)ch;
    line[i] = '\0';
    return i;
}

void fread_nums(FILE *file, int *arr)
{
    for (size_t i = 0; i < ARR_LIM; i++)
    {
        fscanf(file , "%d", arr + i);
    }  
    fgetc(file);
}

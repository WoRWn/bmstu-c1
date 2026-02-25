#include "processing.h"
#include "defines.h"

int process(FILE *f, long *max, long *pre_max)
{
    int exit_code = OK_EXIT_CODE;
    long num;
    int count = 0;
    while (fscanf(f, "%ld", &num) == 1)
    {
        count++;
        if (num > *max)
        {
            *pre_max = *max;
            *max = num;
        }
        else if (num > *pre_max)
            *pre_max = num;
    }
    if (count < 2)
        exit_code = INVALID_INPUT_EXIT_CODE;
    return exit_code;
}

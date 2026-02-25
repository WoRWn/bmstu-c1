#include "defines.h"
#include "processing.h"
#include <limits.h>

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    FILE *file = stdin;
    long max = LONG_MIN;
    long pre_max = LONG_MIN;
    if (exit_code == OK_EXIT_CODE)
    {
        exit_code = process(file, &max, &pre_max);
        fclose(file);
    }
    if (exit_code == OK_EXIT_CODE)
        printf("%ld %ld\n", max, pre_max);
    return exit_code;
}

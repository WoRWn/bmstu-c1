#include "file_operations.h"
#include "defines.h"

FILE *file_input(int argc, char *argv[], int *exit_code)
{
    FILE *file = NULL;
    if (argc > 1)
    {
        file = fopen(argv[1], "r");
        if (file == NULL)
            *exit_code = FILE_NOT_FOUND_EXIT_CODE;
    }
    else
        file = stdin;
    return file;
}

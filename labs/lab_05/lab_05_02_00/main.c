#include "defines.h"
#include "file_operations.h"
#include "processing.h"

int main(int argc, char *argv[])
{
    int exit_code = OK_EXIT_CODE;
    FILE *file = file_input(argc, argv, &exit_code);
    double result;
    if (exit_code == OK_EXIT_CODE)
    {
        exit_code = process(file, &result);
        fclose(file);
    }
    if (exit_code == OK_EXIT_CODE)
        printf("%lf\n", result);
    return exit_code;
}

#include "defines.h"
#include "file_operations.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static bool is_args_valid(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    int exit_code = OK_EXIT_CODE;
    if (!is_args_valid(argc, argv))
        exit_code = INVALID_ARGS_EXIT_CODE;
    else if (strcmp(argv[1], "sb") == 0)
        sort_file(argv[2], &exit_code);
    else if (strcmp(argv[1], "db") == 0)
        filter_file(argv[2], &exit_code);
    else if (strcmp(argv[1], "fb") == 0)
        filter_new_file(argv[2], argv[3], argv[4], &exit_code);
    else if (strcmp(argv[1], "import") == 0)
        import_file(argv[2], argv[3], &exit_code);
    else if (strcmp(argv[1], "export") == 0)
        export_file(argv[2], argv[3], &exit_code);
    return exit_code;
}

bool is_args_valid(int argc, char *argv[])
{
    bool flag = false;
    if (argc == 3 && (strcmp(argv[1], "sb") == 0 || strcmp(argv[1], "db") == 0))
        flag = true;
    else if (argc == 4 && (strcmp(argv[1], "import") == 0 || strcmp(argv[1], "export") == 0))
        flag = true;
    else if (argc == 5 && strcmp(argv[1], "fb") == 0)
        flag = true;
    return flag;
}

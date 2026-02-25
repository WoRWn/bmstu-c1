/*
 * Используемый целочисленный тип: int
 * Алгоритм сортировки: пузырьковая сортировка, оптимизированная флагом проверки обмена на каждом проходе
 * Направление упорядчивания: по возрастанию
 */

#include "defines.h"
#include "file_operations.h"
#include <stdbool.h>
#include <string.h>

static bool is_args_valid(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    int exit_code = OK_EXIT_CODE;
    if (!is_args_valid(argc, argv))
        exit_code = INVALID_ARGS_EXIT_CODE;
    else if (strcmp(argv[1], "c") == 0)
    {
        int cnt;
        sscanf(argv[2], "%d", &cnt);
        create_file(argv[3], cnt);
    }
    else if (strcmp(argv[1], "p") == 0)
        print_file(argv[2], &exit_code);
    else if (strcmp(argv[1], "s") == 0)
        sort_file(argv[2], &exit_code);
    else if (strcmp(argv[1], "import") == 0)
        import_file(argv[2], argv[3], &exit_code);
    else if (strcmp(argv[1], "export") == 0)
        export_file(argv[2], argv[3], &exit_code);
    return exit_code;
}

bool is_args_valid(int argc, char *argv[])
{
    bool flag = false;
    int num;
    if (argc == 3 && (strcmp(argv[1], "p") == 0 || strcmp(argv[1], "s") == 0))
        flag = true;
    else if (argc == 4 && ((strcmp(argv[1], "c") == 0 && sscanf(argv[2], "%d", &num) == 1) || strcmp(argv[1], "import") == 0 || strcmp(argv[1], "export") == 0))
        flag = true;
    return flag;
}
#include <stdio.h>
#include "defines.h"
#include "fileop.h"

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    data_t data[STR_CNT];

    FILE *inp_file = fopen("input.txt", "rt");
    for (size_t i = 0; i < STR_CNT; i++)
    {
        fscanf(inp_file, "%d", &data[i].flag);
        if (data[i].flag == STR_FLAG)
            freadline(inp_file, data[i].buffer.line, STR_LIM);
        else if (data[i].flag == NUM_FLAG)
            fread_nums(inp_file, data[i].buffer.arr);
    }
    fclose(inp_file);

    FILE *out_file = fopen("output-as-is.txt", "wt");
    for (size_t i = 0; i < STR_CNT; i++)
    {
        fprintf(out_file, "%d ", data[i].flag);
        if (data[i].flag == STR_FLAG)
            fprintf(out_file, "%s", data[i].buffer.line);
        else if (data[i].flag == NUM_FLAG)
        {
            for (size_t j = 0; j < ARR_LIM; j++)
                fprintf(out_file, "%d ", data[i].buffer.arr[j]);
            fprintf(out_file, "\n");
        }
    }
    fclose(out_file);

    return exit_code;
}

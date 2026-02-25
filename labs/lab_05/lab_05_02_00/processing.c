#include "processing.h"
#include "defines.h"
#include "float.h"
#include <math.h>

int process(FILE *f, double *result)
{
    int exit_code = OK_EXIT_CODE;
    double sum = 0;
    int count = 0;
    double num;
    while (fscanf(f, "%lf", &num) == 1)
    {
        count++;
        sum += num;
    }
    if (count == 0)
        exit_code = EMRPY_INPUT_EXIT_CODE;
    else
    {
        fseek(f, 0, SEEK_SET);
        double avg = sum / count;
        size_t i = 0;
        double min_diff;
        while (fscanf(f, "%lf", &num) == 1)
        {
            double diff = fabs(num - avg);
            if (i == 0 || diff < min_diff)
            {
                min_diff = diff;
                *result = num;
            }
            i++;
        }
    }
    return exit_code;
}

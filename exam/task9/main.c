#include <stdio.h>

enum exit_codes
{
    OK_EXIT_CODE,
    INPUT_ERROR_EXIT_CODE,
    RANGE_ERROR_EXIT_CODE
};

enum limits
{
    N = 10
};

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    int mtx[N][N];
    size_t n;
    if (scanf("%zu", &n) != 1)
        exit_code = INPUT_ERROR_EXIT_CODE;
    else if (!(n > 0 && n <= N))
        exit_code = RANGE_ERROR_EXIT_CODE;
    else
    {
        int num = 1;
        for (size_t k = 0; k < n + n - 1; k++)
        {
            if (k % 2 != 0)
            {
                for (size_t i = 0; i < n; i++)
                    for (size_t j = 0; j < n; j++)
                        if (i + j == k)
                            mtx[i][j] = num++;
            }
            else
            {
                for (size_t j = 0; j < n; j++)
                    for (size_t i = 0; i < n; i++)
                        if (i + j == k)
                            mtx[i][j] = num++;
            }
        }
        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = 0; j < n; j++)
                printf("%d ", mtx[i][j]);
            printf("\n");
        }
    }

    return exit_code;
}

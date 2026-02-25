#include <stdio.h>

enum exit_codes
{
    OK_EXIT_CODE,
    INPUT_ERROR_EXIT_CODE,
    RANGE_ERROR_EXIT_CODE,
    NO_NEEDED_ELEMS_EXIT_CODE
};

enum limits
{
    N = 10
};

int input_mtx(int mtx[][N], size_t *n, size_t *m);
int input_mtx_elems(int mtx[][N], size_t n, size_t m);
int change_mtx(int mtx[][N], size_t n, size_t m);
int find_indexes(int mtx[][N], size_t n, size_t m, int *ind1, int *ind2, int *is_rows_swapping);
void swap_rows(int mtx[][N], size_t m, int ind1, int ind2);
void swap_cols(int mtx[][N], size_t n, int ind1, int ind2);

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    int mtx[N][N];
    size_t n, m;
    exit_code = input_mtx(mtx, &n, &m);
    if (exit_code == OK_EXIT_CODE)
        exit_code = change_mtx(mtx, n, m);
    if (exit_code == OK_EXIT_CODE)
    {
        printf("Result:\n");
        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = 0; j < m; j++)
                printf("%d ", mtx[i][j]);
            printf("\n");
        }
    }
    else if (exit_code == INPUT_ERROR_EXIT_CODE)
        printf("Input error\n");
    else if (exit_code == RANGE_ERROR_EXIT_CODE)
        printf("Range error\n");
    else if (exit_code == NO_NEEDED_ELEMS_EXIT_CODE)
        printf("No needed elements\n");
    return exit_code;
}

int input_mtx(int mtx[][N], size_t *n, size_t *m)
{
    int exit_code = OK_EXIT_CODE;
    if (scanf("%zu", n) != 1)
        exit_code = INPUT_ERROR_EXIT_CODE;
    else if (!(*n > 0 && *n <= N))
        exit_code = RANGE_ERROR_EXIT_CODE;
    else
    {
        if (scanf("%zu", m) != 1)
            exit_code = INPUT_ERROR_EXIT_CODE;
        else if (!(*m > 0 && *m <= N))
            exit_code = RANGE_ERROR_EXIT_CODE;
        else
            exit_code = input_mtx_elems(mtx, *n, *m);
    }
    return exit_code;
}

int input_mtx_elems(int mtx[][N], size_t n, size_t m)
{
    int exit_code = OK_EXIT_CODE;
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
            if (scanf("%d", mtx[i] + j) != 1)
                exit_code = INPUT_ERROR_EXIT_CODE;
    return exit_code;
}

int change_mtx(int mtx[][N], size_t n, size_t m)
{
    int is_rows_swapping;
    int ind1, ind2;
    int exit_code = find_indexes(mtx, n, m, &ind1, &ind2, &is_rows_swapping);
    if (exit_code == OK_EXIT_CODE && is_rows_swapping)
        swap_rows(mtx, m, ind1, ind2);
    else if (exit_code == OK_EXIT_CODE && !is_rows_swapping)
        swap_cols(mtx, n, ind1, ind2);
    return exit_code;
}

int find_indexes(int mtx[][N], size_t n, size_t m, int *ind1, int *ind2, int *is_rows_swapping)
{
    int exit_code = OK_EXIT_CODE;
    int min_odd = 2;
    int max_even = 1;
    int ind_i_1, ind_j_1;
    int ind_i_2, ind_j_2;
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < m; j++)
        {
            int num = mtx[i][j];
            if (num % 2 != 0 && (min_odd % 2 == 0 || num < min_odd))
            {
                min_odd = num;
                ind_i_1 = i;
                ind_j_1 = j;
            }
            else if (num % 2 == 0 && (max_even % 2 != 0 || num > max_even))
            {
                max_even = num;
                ind_i_2 = i;
                ind_j_2 = j;
            }
        }
    if (min_odd % 2 == 0 || max_even % 2 != 0)
        exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    else if (ind_i_1 != ind_i_2)
    {
        *ind1 = ind_i_1;
        *ind2 = ind_i_2;
        *is_rows_swapping = 1;
    }
    else
    {
        *ind1 = ind_j_1;
        *ind2 = ind_j_2;
        *is_rows_swapping = 0;
    }
    printf("rows swapping?%d\n", *is_rows_swapping);
    return exit_code;
}

void swap_rows(int mtx[][N], size_t m, int ind1, int ind2)
{
    for (size_t j = 0; j < m; j++)
    {
        int temp = mtx[ind1][j];
        mtx[ind1][j] = mtx[ind2][j];
        mtx[ind2][j] = temp;
    }
}

void swap_cols(int mtx[][N], size_t n, int ind1, int ind2)
{
    for (size_t i = 0; i < n; i++)
    {
        int temp = mtx[i][ind1];
        mtx[i][ind1] = mtx[i][ind2];
        mtx[i][ind2] = temp;
    }
}

#include <stdio.h>

enum exit_codes
{
    OK_EXIT_CODE,
    INPUT_ERROR_EXIT_CODE,
    RANGE_ERROR_EXIT_CODE,
    NOT_SQUARE_MTX_EXIT_CODE,
    NO_NEEDED_ELEMS_EXIT_CODE
};

enum limits
{
    N = 10
};

int input_square_mtx(int mtx[][N], size_t *n, size_t *m);
int input_mtx_elems(int mtx[][N], size_t n, size_t m);
int find_first_triangle_max(int mtx[][N], size_t n, int *exit_code);
int find_second_triangle_min(int mtx[][N], size_t n, int *exit_code);
int find_third_triangle_sum(int mtx[][N], size_t n, int *exit_code);
int find_forth_triangle_prod(int mtx[][N], size_t n, int *exit_code);
int find_diagonals_neg_cnt(int mtx[][N], size_t n, int *exit_code);

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    int mtx[N][N];
    size_t n, m;
    exit_code = input_square_mtx(mtx, &n, &m);
    int max;
    int min;
    int sum;
    int prod;
    int neg_cnt;
    if (exit_code == OK_EXIT_CODE)
        max = find_first_triangle_max(mtx, n, &exit_code);
    if (exit_code == OK_EXIT_CODE)
        min = find_second_triangle_min(mtx, n, &exit_code);
    if (exit_code == OK_EXIT_CODE)
        sum = find_third_triangle_sum(mtx, n, &exit_code);
    if (exit_code == OK_EXIT_CODE)
        prod = find_forth_triangle_prod(mtx, n, &exit_code);
    if (exit_code == OK_EXIT_CODE)
        neg_cnt = find_diagonals_neg_cnt(mtx, n, &exit_code);
    if (exit_code == OK_EXIT_CODE)
    {
        printf("%d\n", max);
        printf("%d\n", min);
        printf("%d\n", sum);
        printf("%d\n", prod);
        printf("%d\n", neg_cnt);
    }
    else
        printf("No needed element\n");
    return exit_code;
}

int input_square_mtx(int mtx[][N], size_t *n, size_t *m)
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
        else if (*n != *m)
            exit_code = NOT_SQUARE_MTX_EXIT_CODE;
        else
            input_mtx_elems(mtx, *n, *m);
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

int find_first_triangle_max(int mtx[][N], size_t n, int *exit_code)
{
    int elems_exist = 0;
    int max = mtx[0][1];
    for (size_t i = 0; i < n / 2; i++)
        for (size_t j = i + 1; j < n - i - 1; j++)
            if (mtx[i][j] >= max)
            {
                max = mtx[i][j];
                elems_exist = 1;
            }
    if (!elems_exist)
        *exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    return max;
}

int find_second_triangle_min(int mtx[][N], size_t n, int *exit_code)
{
    int elems_exist = 0;
    int min = mtx[1][n - 1];
    for (size_t i = 1; i < n / 2; i++)
        for (size_t j = n - i; j < n; j++)
            if (mtx[i][j] <= min)
            {
                min = mtx[i][j];
                elems_exist = 1;
            }
    for (size_t i = n / 2; i < n - 1; i++)
        for (size_t j = i + 1; j < n; j++)
            if (mtx[i][j] < min)
            {
                min = mtx[i][j];
                elems_exist = 1;
            }
    if (!elems_exist)
        *exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    return min;
}

int find_third_triangle_sum(int mtx[][N], size_t n, int *exit_code)
{
    int elems_exist = 0;
    int sum = 0;
    for (size_t i = n / 2 + 1; i < n; i++)
        for (size_t j = n - i; j < i; j++)
        {
            sum += mtx[i][j];
            elems_exist = 1;
        }
    if (!elems_exist)
        *exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    return sum;
}

int find_forth_triangle_prod(int mtx[][N], size_t n, int *exit_code)
{
    int elems_exist = 0;
    int prod = 1;
    for (size_t i = 1; i < n / 2; i++)
        for (size_t j = 0; j < i; j++)
        {
            prod *= mtx[i][j];
            elems_exist = 1;
        }
    for (size_t i = n / 2; i < n - 1; i++)
        for (size_t j = 0; j < n - i - 1; j++)
        {
            prod *= mtx[i][j];
            elems_exist = 1;
        }
    if (!elems_exist)
        *exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    return prod;
}

int find_diagonals_neg_cnt(int mtx[][N], size_t n, int *exit_code)
{
    int cnt = 0;
    for (size_t i = 0; i < n; i++)
    {
        if (mtx[i][i] < 0)
            cnt++;
        if (mtx[i][n - i - 1] < 0)
            cnt++;
    }
    if (cnt == 0)
        *exit_code = NO_NEEDED_ELEMS_EXIT_CODE;
    return cnt;
}

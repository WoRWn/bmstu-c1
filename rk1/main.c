#include <stdio.h>
#include <stdbool.h>
#define N 12
#define OK_EXIT_CODE 0
#define WRONG_ITERS_EXIT_CODE 1

void init_matrix(int matrix[N][N]);
void input_matrix(int matrix[N][N]);
void create_new_iter_matrix(int matrix[N][N], int new_matrix[N][N]);
bool check_alive(int matrix[N][N], int *cur_i, int *cur_j);
bool check_dead(int matrix[N][N], int *cur_i, int *cur_j);
void update_matrix(int matrix[N][N], int new_matrix[N][N]);
void print_matrix(int matrix[N][N]);

int main(void)
{
    int iters;
    int exit_code = OK_EXIT_CODE;
    int input_check = scanf("%d", &iters);
    if (input_check != 1 || iters <= 0)
        exit_code = WRONG_ITERS_EXIT_CODE;
    int matrix[N][N];
    if (exit_code == OK_EXIT_CODE)
    {
        init_matrix(matrix);
        input_matrix(matrix);
        print_matrix(matrix);
        int new_matrix[N][N];
        init_matrix(new_matrix);
        for (int i = 0; i < iters; i++)
        {
            create_new_iter_matrix(matrix, new_matrix);  //! блок for не в {}
            update_matrix(matrix, new_matrix);
        }
        print_matrix(matrix);
    }
    return exit_code;
}


void init_matrix(int matrix[N][N])
{   
    for (int i = 0; i < N; i++)
    if (i == 0 || i == N - 1)
        for (int j = 0; j < N; j++)
            matrix[i][j] = 0;
    else
    {
        matrix[i][0] = 0;
        matrix[i][N - 1] = 0;
    }
}

void input_matrix(int matrix[N][N])
{
    char sym;
    for (int i = 1; i < N - 1; i++)
    {
        for (int j = 1; j < N - 1; j++)
        {
            scanf(" %c", &sym); //! не хватало пробела в спецификации
            if (sym == '.')
                matrix[i][j] = 0;
            else
                matrix[i][j] = 1;
        }
    }
}


void create_new_iter_matrix(int matrix[N][N], int new_matrix[N][N])
{
    bool flag;
    for (int i = 1; i < N - 1; i++)
        for (int j = 1; j < N - 1; j++)
        {
            if (matrix[i][j] == 0)
                flag = check_dead(matrix, &i, &j);
            else
                flag = check_alive(matrix, &i, &j);
            if (flag)
                    new_matrix[i][j] = 1;
            else
                new_matrix[i][j] = 0; //! не обновлял мертвые клетки
        }
}




bool check_alive(int matrix[N][N], int *cur_i, int *cur_j)
{
    bool is_alive = true;
    int count_alive = 0;
    for (int i = *cur_i - 1; i < *cur_i + 2; i++)
        for (int j = *cur_j - 1; j < *cur_j + 2; j++)
        {
            if (matrix[i][j] == 1 && (*cur_i != i || *cur_j != j))
                count_alive += 1;
        }
    if (count_alive != 2 && count_alive != 3)
        is_alive = false;
    return is_alive;
}


bool check_dead(int matrix[N][N], int *cur_i, int *cur_j)
{
    bool is_alive = false;
    int count_alive = 0;
    for (int i = *cur_i - 1; i < *cur_i + 2; i++)
        for (int j = *cur_j - 1; j < *cur_j + 2; j++)
        {
            if (matrix[i][j] == 1 && (*cur_i != i || *cur_j != j))
                count_alive += 1;
        }
    if (count_alive == 3)
        is_alive = true;
    return is_alive;
}


void update_matrix(int matrix[N][N], int new_matrix[N][N])
{
    for (int i = 1; i < N - 1; i++)
        for (int j = 1; j < N - 1; j++)
            matrix[i][j] = new_matrix[i][j];
}


void print_matrix(int matrix[N][N])
{
    printf("Результат: \n");
    for (int i = 1; i < N - 1; i++)
    {
        for (int j = 1; j < N - 1; j++)
        {
            if (matrix[i][j] == 0)
                printf(".");
            else
                 printf("#");
        }
        printf("\n");
    }
}

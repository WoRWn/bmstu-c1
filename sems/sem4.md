# Семинар 4 "Многомерные массивы"

```
array[n] -> *
```

```
matrix[n][m] -/> **
```

Способ передавать матрицу как "**":
``` c
int *pm = matrix[n]
for (int i = 0; i < n; i++)
{
    pm[i] = matrix[i];
}
```

```
pm[n] -> **
```

Ввод матрицы
``` c
#define N 10
#define M 10

int input_matrix(int **matrix, int *n, int *m)
{
    int exit_code = 0;
    int input_check = scanf("%d %d", n, m);
    if (input_check != 2 || *n <= 0 || *m <= 0 || *n >= N || *m <= M)
        exit_code = 1;
    if (exit_code == 0)
    {
        int input_elem_check;
        for (int i = 0; i < *n; i++)
            for (int j = 0; j < *m; j++)
            {
                input_elem_check = scanf("%d", matrix[i] + j); // *(matr + i) + j || matrix[i] + j || &matrix[i][j] - плохой вариант, тк <=> &*(matr[i] + j) 
                if (input_elem_check != 1)
                    exit_code = 1;
            }
    }
    return exit_code;
}
```

Максимальное число в верхнетреугольной матрице, исключая главную диагональ
``` c
void max(int *matrix, int n, int m, int *max_elem)
{
    max_elem = *((*matrix + 0) + 1);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (*(matrix[i] + j) > *max_elem)
                *max_elem = *(matrix[i] + j);
}
```

Сортировка матрицы змейкой, начиная сверху слева
``` c
void sort(int **matrix, int n, int m)
{
    int flag = 0;
    int temp = 0;
    for (int i = 0; i < n; i++)
    {
        while (flag == 0)
        {
            flag = 1;
            for (int j = 1; j < m; j++)
                if ((matrix[i][j-1] > matrix[i][j] && i % 2 == 0 || ) || (!i % 2 == 0 && matrix[i][j-1] < matrix[i][j]))
                {
                    temp = matrix[i][j];
                    matrix[i][j] = matrix[i][j-1];
                    matrix[i][j-1] = temp;
                    flag = 0;
                }
        }       
    }
}

```
#include <stdio.h>
#include <math.h>
#include <stdbool.h>

bool is_valid(int);
double series_sum(double, double);

int main(void)
{
    double func, sum = 0, x;
    int n = 0;
    int exit_code = 0;
    do
    {
        printf("Введите x: ");
        int input_check = scanf("%lf", &x);
        if (! is_valid(input_check))
        {
            exit_code = 1;
            break;
        }
        if (x >= 0)
        {
            sum = series_sum(sum, n + 1 + x);
            n += 1;
        }
    }
    while (x >= 0);
    if (exit_code == 0)
    {
        if (n == 0)
            exit_code = 1;
        else
        {
            func = 1.0 / n * sum;
            printf("Значение функции: %lf\n", func);
        }
    }
    return exit_code;
}


bool is_valid(int check)
{
    return check == 1;
}


double series_sum(double sum, double member)
{
    sum += sqrt(member);
    return sum;
}

#include <stdio.h>
#include <math.h>
#include <stdbool.h>

bool is_valid(int, double, double);
double series_sum(double, double, double, double);

int main(void)
{
    double x, eps;
    printf("Введите аргумент x и точность вычисления: ");
    int input_check = scanf("%lf %lf", &x, &eps);
    int exit_code;
    if (! is_valid(input_check, eps, x))
        exit_code = 1;
    else
    {
        exit_code = 0;
        double sum = series_sum(-2 * 3 * x / 2, 1 + -2 * 3 * x / 2, x, eps);
        double func = 1 / pow(1 + x, 3);
        double abs_err = fabs(func - sum);
        double rel_err = abs_err / fabs(func);
        printf("Приближенное значение: %lf Точное значение: %lf\n", sum, func);
        printf("Абсолютная погрешность: %lf Относительная погрешность: %lf\n", abs_err, rel_err);
    }
    return exit_code;
}


bool is_valid(int check, double eps, double x)
{
    return (check == 2 && eps > 0 && eps <= 1 && x < 1 && x > -1);
}


double series_sum(double member, double sum, double x, double eps)
{
    int num = 2;
    do
    {
        num += 1;
        member *= -1 * (num + 1) * x / (num - 1);
        sum += member;
    }
    while (fabs(member) >= eps);
    return sum;
}

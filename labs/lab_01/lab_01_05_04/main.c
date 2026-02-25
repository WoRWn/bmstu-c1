#include <stdio.h>
#include <math.h>
#include <stdbool.h>

void decompose(int);
bool is_valid(int, int);

int main(void)
{
    int n;
    printf("Введите натуральное число: ");
    int input_check = scanf("%d", &n);
    int exit_code;
    if (! is_valid(input_check, n))
        exit_code = 1;
    else
    {
        exit_code = 0;
        if (n != 1)
        {
            printf("Разложение на простые множители: ");
            decompose(n);
            printf("\n");
        }
    }
    return exit_code;
}


void decompose(int n)
{
    int div = 2;
    while (div * div <= n)
    {
        while (n % div == 0)
        {
            printf("%d ", div);
            n /= div;
        }
        div += 1;
    }
    if (n > 1)
        printf("%d", n);
}


bool is_valid(int check, int num)
{
    return (check == 1 && num > 0);
}

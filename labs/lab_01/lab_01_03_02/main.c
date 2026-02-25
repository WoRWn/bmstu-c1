#include <stdio.h>

double total_resistance(double, double, double);

int main(void)
{
    double r1, r2, r3;
    printf("Введите сопротивления трех резисторов: ");
    scanf("%lf %lf %lf", &r1, &r2, &r3);
    double resistance = total_resistance(r1, r2, r3);
    printf("Сопротивление соединения: %lf\n", resistance);
    return 0;
}


double total_resistance(double r1, double r2, double r3)
{
    double res = 1 / (1 / r1 + 1 / r2 + 1 / r3);
    return res;
}

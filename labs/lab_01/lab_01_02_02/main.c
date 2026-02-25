#include <stdio.h>
#include <math.h>

double side(double, double, double, double);
double perimetr(double, double, double);

int main(void)
{
    double xa, ya, xb, yb, xc, yc;
    printf("Введите координаты точки A: ");
    scanf("%lf %lf", &xa, &ya);
    printf("Введите координаты точки B: ");
    scanf("%lf %lf", &xb, &yb);
    printf("Введите координаты точки C: ");
    scanf("%lf %lf", &xc, &yc);
    double ab = side(xb, xa, yb, ya);
    double bc = side(xc, xb, yc, yb);
    double ac = side(xc, xa, yc, ya);
    double p = perimetr(ab, bc, ac);
    printf("Периметр треугольника: %lf\n", p);
    return 0;
}


double side(double x1, double x2, double y1, double y2)
{
    double side = sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
    return side;
}


double perimetr(double side1, double side2, double side3)
{
    double p = side1 + side2 + side3;
    return p;
}

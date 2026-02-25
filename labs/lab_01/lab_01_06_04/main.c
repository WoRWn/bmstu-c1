#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#define EPS 1E-5

bool is_valid(int, double, double, double, double);
int vertical_line(double, double, double, double, double);
int horizontal_line(double, double, double, double, double);
int inclined_line(double, double, double, double, double, double);
int belongs_to_segment(double, double, double, double, double, double);

int main(void)
{
    double xq, yq, xr, yr, xp, yp;
    printf("Введите координаты точек отрезка Q и R и произвольной точки P: ");
    int input_check = scanf("%lf %lf %lf %lf %lf %lf", &xq, &yq, &xr, &yr, &xp, &yp);
    int exit_code;
    if (! is_valid(input_check, xq, yq, xr, yr))
        exit_code = 1;
    else
    {
        exit_code = 0;
        int output = belongs_to_segment(xq, yq, xr, yr, xp, yp);
        printf("%d\n", output);
    }
    return exit_code;
}


bool is_valid(int check, double x1, double y1, double x2, double y2)
{
    return (check == 6 && !(fabs(x1 - x2) <= EPS && fabs(y1 - y2) <= EPS));
}


int belongs_to_segment(double x1, double y1, double x2, double y2, double x, double y)
{
    int output;
    if (fabs(x1 - x2) <= EPS)
        output = vertical_line(x1, y1, y2, x, y);
    else if (fabs(y1 - y2) <= EPS)
        output = horizontal_line(x1, y1, x2, x, y);
    else
        output = inclined_line(x1, y1, x2, y2, x, y);
    return output;
}


int vertical_line(double x1, double y1, double y2, double x, double y)
{
    int output;
    if (fabs(x - x1) <= EPS && ((y1 <= y && y <= y2) || (y2 <= y && y <= y1)))
        output = 1;
    else
        output = 0;
    return output;
}


int horizontal_line(double x1, double y1, double x2, double x, double y)
{
    int output;
    if (fabs(y - y1) <= EPS && ((x1 <= x && x <= x2) || (x2 <= x && x <= x1)))
        output = 1;
    else
        output = 0;
    return output;
}


int inclined_line(double x1, double y1, double x2, double y2, double x, double y)
{
    int output;
    if (((x1 <= x && x <= x2) || (x2 <= x && x <= x1)) && ((y1 <= y && y <= y2) || (y2 <= y && y <= y1)))
    {
        if (fabs((x - x1) / (x2 - x1) - (y - y1) / (y2 - y1)) <= EPS)
            output = 1;
        else
            output = 0;
    }
    else
        output = 0;
    return output;       
}

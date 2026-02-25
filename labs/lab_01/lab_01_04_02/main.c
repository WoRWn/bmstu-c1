#include <stdio.h>

int hours(int);
int minutes(int);
int seconds(int);


int main(void)
{
    int secs;
    printf("Введите время в секундах: ");
    scanf("%d", &secs);
    int h = hours(secs);
    int m = minutes(secs);
    int s = seconds(secs);
    printf("Это %d часов %d минут %d секунд\n", h, m, s);
    return 0;
}


int hours(int s)
{
    int hours = s / 3600;
    return hours;
}


int minutes(int s)
{
    int minutes = s % 3600 / 60;
    return minutes;
}


int seconds(int s)
{
    int seconds = s % 60;
    return seconds;
}

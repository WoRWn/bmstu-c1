#include "validation.h"
#include "my_string.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#define MONTHS_COUNT 12
enum month
{
    JAN = 1,
    FEB,
    MAR,
    APR,
    MAY,
    JUN,
    JUL,
    AUG,
    SEP,
    OCT,
    NOV,
    DEC
};
enum days
{
    FEB_DAYS = 28,
    LEAP_FEB_DAYS,
    SHORT_MONTH_DAYS,
    LONG_MONTH_DAYS
};

static bool is_valid_day(char *day, int *month_num, int *year_num);
static bool is_valid_month(char *month, int *month_num);
static bool is_valid_year(char *year, int *year_num);
static bool is_leap_year(int year_num);

bool is_valid_date(char date_array[][WORD_LEN + 1], size_t word_cnt)
{
    int month_num = 0;
    int year_num = 0;
    return word_cnt == 3 && is_valid_month(date_array[1], &month_num) && is_valid_year(date_array[2], &year_num) && is_valid_day(date_array[0], &month_num, &year_num);
}

bool is_valid_day(char *day, int *month_num, int *year_num)
{
    bool value_flag = false;
    int day_num = 0;
    int check = sscanf(day, "%d", &day_num);
    if (check == 1)
    {
        if (*month_num == FEB && day_num > 0 && (day_num <= FEB_DAYS || (is_leap_year(*year_num) && day_num <= LEAP_FEB_DAYS)))
            value_flag = true;
        else if ((*month_num == APR || *month_num == JUN || *month_num == SEP || *month_num == NOV) && day_num <= SHORT_MONTH_DAYS && day_num > 0)
            value_flag = true;
        else if ((*month_num == JAN || *month_num == MAR || *month_num == MAY || *month_num == JUL || *month_num == AUG || *month_num == OCT || *month_num == DEC) && day_num <= LONG_MONTH_DAYS && day_num > 0)
            value_flag = true;
    }
    return check == 1 && value_flag && day[0] != '+';
}

bool is_valid_month(char *month, int *month_num)
{
    char *months[MONTHS_COUNT] = { "january", "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december" };
    bool flag = false;
    for (size_t i = 0; i < MONTHS_COUNT && !flag; i++)
    {
        flag = my_strcasecmp(month, months[i]);
        if (flag)
            *month_num = i + 1;
    }
    return flag;
}

bool is_valid_year(char *year, int *year_num)
{
    bool value_flag;
    int check = sscanf(year, "%d", year_num);
    if (check == 1)
        value_flag = (*year_num >= 1000 && *year_num < 10000);
    return check == 1 && value_flag && year[0] != '+';
}

bool is_leap_year(int year_num)
{
    bool flag = false;
    if ((year_num % 400 == 0) || (year_num % 100 != 0 && year_num % 4 == 0))
        flag = true;
    return flag;
}

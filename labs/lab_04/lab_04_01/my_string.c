#include "my_string.h"

char *my_strpbrk(const char *str1, const char *str2)
{
    char *p_ch = NULL;
    for (char *s1 = (char *)str1; *s1 && !p_ch; s1++)
        for (char *s2 = (char *)str2; *s2 && !p_ch; s2++)
            if (*s1 == *s2)
                p_ch = s1;
    return p_ch;
}

size_t my_strspn(const char *str1, const char *str2)
{
    size_t count = 0;
    while (*str1 && my_strchr(str2, *str1))
    {
        count++;
        str1++;
    }
    return count;
}

size_t my_strcspn(const char *str1, const char *str2)
{
    size_t count = 0;
    while (*str1 && !my_strchr(str2, *str1))
    {
        count++;
        str1++;
    }
    return count;
}

char *my_strchr(const char *str, char ch)
{
    while (*str && *str != ch)
        str++;
    return *str == ch ? (char *)str : NULL;
}

char *my_strrchr(const char *str, char ch)
{
    char *p_ch = NULL;
    do
    {
        if (*str == ch)
            p_ch = (char *)str;
    } while (*str++);
    return p_ch;
}

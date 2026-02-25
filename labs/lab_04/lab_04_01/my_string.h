#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdio.h>

char *my_strpbrk(const char *str1, const char *str2);
size_t my_strspn(const char *str1, const char *str2);
size_t my_strcspn(const char *str1, const char *str2);
char *my_strchr(const char *str, char ch);
char *my_strrchr(const char *str, char ch);

#endif

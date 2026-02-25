#include "testing.h"
#include "my_string.h"
#include <stdio.h>
#include <string.h>
enum functions
{
    STRPBRK = 0,
    STRSPN,
    STRCSPN,
    STRCHR,
    STRRCHR
};

static void test(char *str1, char *str2, int function, int *failed_tests);

void test_functions(int *failed_strpbrk, int *failed_strspn, int *failed_strcspn, int *failed_strchr, int *failed_strrchr)
{
    test("abcdef", "xyz", STRPBRK, failed_strpbrk);
    test("abcdef", "def", STRPBRK, failed_strpbrk);
    test("aabbcc", "b", STRPBRK, failed_strpbrk);

    test("aaabbb", "a", STRSPN, failed_strspn);
    test("abc", "a", STRSPN, failed_strspn);
    test("xyz", "x", STRSPN, failed_strspn);

    test("abcdef", "xyz", STRCSPN, failed_strcspn);
    test("abcdef", "cde", STRCSPN, failed_strcspn);
    test("hello", "aeiou", STRCSPN, failed_strcspn);

    test("hello world", "x", STRCHR, failed_strchr);
    test("hello", "l", STRCHR, failed_strchr);
    test("hello", "\0", STRCHR, failed_strchr);

    test("hello world", "o", STRRCHR, failed_strrchr);
    test("hello", "l", STRRCHR, failed_strrchr);
    test("hello", "\0", STRRCHR, failed_strrchr);
}

void test(char *str1, char *str2, int function, int *failed_tests)
{
    if (function == STRPBRK)
    {
        if (my_strpbrk(str1, str2) != strpbrk(str1, str2))
            (*failed_tests)++;
    }
    else if (function == STRSPN)
    {
        if (my_strspn(str1, str2) != strspn(str1, str2))
            (*failed_tests)++;
    }
    else if (function == STRCSPN)
    {
        if (my_strcspn(str1, str2) != strcspn(str1, str2))
            (*failed_tests)++;
    }
    else if (function == STRCHR)
    {
        char ch = *str2;
        if (my_strchr(str1, ch) != strchr(str1, ch))
            (*failed_tests)++;
    }
    else if (function == STRRCHR)
    {
        char ch = *str2;
        if (my_strrchr(str1, ch) != strrchr(str1, ch))
            (*failed_tests)++;
    }
}

void print_results(int *failed_strpbrk, int *failed_strspn, int *failed_strcspn, int *failed_strchr, int *failed_strrchr)
{
    printf("Result:\n");
    printf("strpbrk: %d failed\n", *failed_strpbrk);
    printf("strspn: %d failed\n", *failed_strspn);
    printf("strcspn: %d failed\n", *failed_strcspn);
    printf("strchr: %d failed\n", *failed_strchr);
    printf("strrchr: %d failed\n", *failed_strrchr);
}

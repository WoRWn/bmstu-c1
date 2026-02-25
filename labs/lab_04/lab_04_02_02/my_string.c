#include "my_string.h"
#include <stdbool.h>
#include <stdio.h>

static bool my_strcmp(char *str1, char *str2);

void read_line(char words[MAX_WORDS][WORD_LEN], size_t *word_cnt)
{
    int ch;
    size_t i = 0;
    while ((ch = getchar()) != '\n' && ch != EOF && *word_cnt < MAX_WORDS)
    {
        if (ch != ' ' && ch != ',' && ch != ';' && ch != ':' && ch != '-' && ch != '.' && ch != '!' && ch != '?' && i < WORD_LEN - 1)
        {
            words[*word_cnt][i++] = ch;
            words[*word_cnt][i] = '\0';
        }
        else if (i > 0)
        {
            (*word_cnt)++;
            i = 0;
        }
    }
    if (i > 0)
        (*word_cnt)++;
}

bool my_strcmp(char *str1, char *str2)
{
    bool flag = true;
    while ((*str1 || *str2) && flag)
    {
        if (*str1 && *str2 && *str1 == *str2)
        {
            str1++;
            str2++;
        }
        else
            flag = false;
    }
    return flag;
}

void find_print_duplicate_words(char line_1[MAX_WORDS][WORD_LEN], char line_2[MAX_WORDS][WORD_LEN], size_t *word_cnt_1, size_t *word_cnt_2)
{
    printf("Result: ");
    for (size_t i = 0; i < *word_cnt_1; i++)
    {
        bool is_found = false;
        for (size_t j = 0; j < *word_cnt_2 && !is_found; j++)
        {
            if (my_strcmp(line_1[i], line_2[j]))
            {
                is_found = true;
                printf("%s yes\n", line_1[i]);
            }
        }
        if (!is_found)
            printf("%s no\n", line_1[i]);
    }
}

void find_unique_words(char words[MAX_WORDS][WORD_LEN], size_t *word_cnt, char unique_words[MAX_WORDS][WORD_LEN], size_t *unique_word_cnt)
{
    bool is_unique;
    for (size_t i = 0; i < *word_cnt; i++)
    {
        is_unique = true;
        for (size_t j = 0; j < i && is_unique; j++)
            if (my_strcmp(words[i], words[j]))
                is_unique = false;
        if (is_unique)
        {
            for (size_t k = 0; k < WORD_LEN; k++)
                unique_words[*unique_word_cnt][k] = words[i][k];
            (*unique_word_cnt)++;
        }
    }
}

#include "my_string.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#define WRONG_INPUT_EXIT_CODE 1

bool my_strcasecmp(char *str1, char *str2)
{
    bool flag = true;
    while ((*str1 || *str2) && flag)
    {
        if (*str1 && *str2 && tolower(*str1) == tolower(*str2))
        {
            str1++;
            str2++;
        }
        else
            flag = false;
    }
    return flag;
}

void create_word_array(char *line, char words[][WORD_LEN + 1], size_t *word_cnt, int *exit_code)
{
    if (fgets(line, LINE_LEN + 1, stdin) == NULL || (strlen(line) == LINE_LEN && line[LINE_LEN - 1] != '\n'))
        *exit_code = WRONG_INPUT_EXIT_CODE;
    else
    {
        line[strcspn(line, "\n")] = '\0';
        char *word = strtok(line, " \t\n-");
        while (word != NULL && *word_cnt < WORDS_COUNT)
        {
            strncpy(words[*word_cnt], word, WORD_LEN);
            words[(*word_cnt)++][WORD_LEN] = '\0';
            word = strtok(NULL, " \t\n-");
        }
    }
}

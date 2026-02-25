#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DELIMETERS " .,:;"

enum exit_codes
{
    OK_EXIT_CODE
};

enum limits
{
    MAX_LINE_LEN = 256,
    MAX_WORD_LEN = 16,
    MAX_WORDS_CNT = 16
};

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line[MAX_LINE_LEN];
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = '\0';
    size_t words_cnt = 0;
    char words_arr[MAX_WORDS_CNT][MAX_WORD_LEN];
    char *word = strtok(line, DELIMETERS);
    while (word)
    {
        strncpy(words_arr[words_cnt++], word, sizeof(words_arr[0]) - 1);
        words_arr[words_cnt][MAX_WORD_LEN] = '\0';
        word = strtok(NULL, DELIMETERS);
    }
    for (size_t i = 0; i < words_cnt; i++)
    {
        size_t len = strlen(words_arr[i]);
        if (words_arr[i][0] == '"' && words_arr[i][len - 1] == '"')
            for (size_t j = 1; j < len - 1; j++)
            {
                if (j % 2 != 0)
                    words_arr[i][j] = toupper(words_arr[i][j]);
                else
                    words_arr[i][j] = tolower(words_arr[i][j]);
            }
    }
    char new_line[MAX_LINE_LEN];
    for (size_t i = 0; i < words_cnt; i++)
    {
        strcat(new_line, words_arr[i]);
        strcat(new_line, " ");
    }
    puts(new_line);
    return exit_code;
}
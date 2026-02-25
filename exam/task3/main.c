#include <ctype.h>
#include <stdio.h>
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

static int is_palindrome(char *word);

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line[MAX_LINE_LEN];
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = '\0';
    char words_arr[MAX_WORDS_CNT][MAX_WORD_LEN];
    size_t words_cnt = 0;
    char *word = strtok(line, DELIMETERS);
    while (word)
    {
        strncpy(words_arr[words_cnt++], word, sizeof(words_arr[0]) - 1);
        words_arr[words_cnt - 1][MAX_WORD_LEN] = '\0';
        word = strtok(NULL, DELIMETERS);
    }
    for (size_t i = 0; i < words_cnt; i++)
    {
        if (is_palindrome(words_arr[i]))
            for (size_t j = 0; j < strlen(words_arr[i]); j++)
                words_arr[i][j] = toupper(words_arr[i][j]);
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

int is_palindrome(char *word)
{
    int result = 1;
    size_t len = strlen(word);
    for (size_t i = 0; i < len / 2 && result; i++)
    {
        if (word[i] != word[len - i - 1])
            result = 0;
    }
    return result;
}

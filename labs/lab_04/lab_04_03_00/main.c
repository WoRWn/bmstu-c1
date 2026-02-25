#include "my_string.h"
#include <stdio.h>
#include <string.h>
#define OK_EXIT_CODE 0
#define EMPTY_INPUT_STR_EXIT_CODE 1
#define EMPTY_OUTPUT_STR_EXIT_CODE 2

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line[LINE_LEN + 1];
    char words[MAX_WORDS_COUNT][WORD_LEN + 1];
    size_t words_cnt = 0;
    create_words_array(line, words, &words_cnt);
    char new_line[LINE_LEN + 1];
    if (words_cnt > 1)
    {
        size_t new_words_cnt = 0;
        create_new_line(words, new_line, &words_cnt, &new_words_cnt);
        if (new_words_cnt <= 0)
            exit_code = EMPTY_OUTPUT_STR_EXIT_CODE;
    }
    else if (words_cnt == 1)
        exit_code = EMPTY_OUTPUT_STR_EXIT_CODE;
    else
        exit_code = EMPTY_INPUT_STR_EXIT_CODE;
    if (exit_code == OK_EXIT_CODE)
        printf("Result: %s\n", new_line);
    return exit_code;
}

#include "my_string.h"
#include <stdbool.h>
#include <stdio.h>
#define OK_EXIT_CODE 0
#define EMPTY_STR_EXIT_CODE 1

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line_1[MAX_WORDS][WORD_LEN];
    size_t word_cnt_1 = 0;
    read_line(line_1, &word_cnt_1);
    char line_2[MAX_WORDS][WORD_LEN];
    size_t word_cnt_2 = 0;
    read_line(line_2, &word_cnt_2);
    if (word_cnt_1 == 0 || word_cnt_2 == 0)
        exit_code = EMPTY_STR_EXIT_CODE;
    else
    {
        char unique_line_1[MAX_WORDS][WORD_LEN];
        size_t unique_word_cnt_1 = 0;
        find_unique_words(line_1, &word_cnt_1, unique_line_1, &unique_word_cnt_1);
        find_print_duplicate_words(unique_line_1, line_2, &unique_word_cnt_1, &word_cnt_2);
    }
    return exit_code;
}

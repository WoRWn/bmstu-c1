#include "my_string.h"
#include "validation.h"
#include <stdio.h>
#define OK_EXIT_CODE 0

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line[LINE_LEN + 1];
    char date_array[WORDS_COUNT][WORD_LEN + 1];
    size_t word_cnt = 0;
    create_word_array(line, date_array, &word_cnt, &exit_code);
    if (exit_code == OK_EXIT_CODE && is_valid_date(date_array, word_cnt))
        printf("YES");
    else if (exit_code == OK_EXIT_CODE)
        printf("NO");
    return exit_code;
}

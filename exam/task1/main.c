#include <limits.h>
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
    MAX_WORD_CNT = 16,
    BASE = 10
};

int main(void)
{
    int exit_code = OK_EXIT_CODE;
    char line[MAX_LINE_LEN];
    fgets(line, sizeof(line), stdin);
    line[strcspn(line, "\n")] = '\0';
    char word_arr[MAX_WORD_CNT][MAX_WORD_LEN];
    size_t word_cnt = 0;
    char *word = strtok(line, DELIMETERS);
    while (word)
    {
        strncpy(word_arr[word_cnt++], word, sizeof(word_arr[0]) - 1);
        word_arr[word_cnt - 1][MAX_WORD_LEN - 1] = '\0';
        word = strtok(NULL, DELIMETERS);
    }
    printf("%zu", word_cnt);
    long max_num = LONG_MIN, min_num = LONG_MAX;
    size_t max_num_ind, min_num_ind;
    int num_cnt = 0;
    char *endptr;
    for (size_t i = 0; i < word_cnt; i++)
    {
        long num = strtol(word_arr[i], &endptr, BASE);
        if (endptr != word_arr[i])
        {
            if (num > max_num)
            {
                max_num = num;
                max_num_ind = i;
            }
            if (num < min_num)
            {
                min_num = num;
                min_num_ind = i;
            }
            num_cnt++;
        }
    }
    if (num_cnt > 1)
    {
        snprintf(word_arr[max_num_ind], sizeof(word_arr[0]), "%ld", min_num);
        snprintf(word_arr[min_num_ind], sizeof(word_arr[0]), "%ld", max_num);
    }
    char new_line[MAX_LINE_LEN];
    for (size_t i = 0; i < word_cnt; i++)
    {
        strcat(new_line, word_arr[i]);
        strcat(new_line, " ");
    }
    puts(new_line);
    return exit_code;
}

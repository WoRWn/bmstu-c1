#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdbool.h>
#include <stdio.h>
#define LINE_LEN 256
#define WORDS_COUNT 128
#define WORD_LEN 16

void create_word_array(char *line, char words[][WORD_LEN + 1], size_t *word_cnt, int *exit_code);
bool my_strcasecmp(char *str1, char *str2);

#endif

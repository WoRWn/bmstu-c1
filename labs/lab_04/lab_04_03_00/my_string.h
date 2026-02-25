#ifndef MY_STRING_H
#include <stdio.h>
#define MY_STRING_H
#define LINE_LEN 256
#define WORD_LEN 16
#define MAX_WORDS_COUNT 128

void create_words_array(char line[LINE_LEN + 1], char words[MAX_WORDS_COUNT][WORD_LEN + 1], size_t *words_cnt);
void create_new_line(char words[MAX_WORDS_COUNT][WORD_LEN + 1], char new_line[LINE_LEN + 1], size_t *words_cnt, size_t *new_word_cnt);

#endif

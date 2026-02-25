#ifndef MY_STRING_H
#define MY_STRING_H
#include <stdbool.h>
#include <stdio.h>
#define WORD_LEN 16
#define LINE_LEN 256
#define MAX_WORDS 128

void read_line(char words[MAX_WORDS][WORD_LEN], size_t *word_cnt);
void find_print_duplicate_words(char line_1[MAX_WORDS][WORD_LEN], char line_2[MAX_WORDS][WORD_LEN], size_t *word_cnt_1, size_t *word_cnt_2);
void find_unique_words(char words[MAX_WORDS][WORD_LEN], size_t *word_cnt, char unique_words[MAX_WORDS][WORD_LEN], size_t *unique_word_cnt);

#endif

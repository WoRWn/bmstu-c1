#include "my_string.h"
#include <string.h>
#define SEPARATORS " ,;.:-.!?"

static void del_first_letter_occurrenses(char *word, char *new_word);

void create_words_array(char line[LINE_LEN + 1], char words[MAX_WORDS_COUNT][WORD_LEN + 1], size_t *words_cnt)
{
    if (fgets(line, LINE_LEN + 1, stdin) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';
        char *word = strtok(line, SEPARATORS);
        while (word != NULL && *words_cnt < MAX_WORDS_COUNT)
        {
            strncpy(words[*words_cnt], word, WORD_LEN);
            words[*words_cnt][WORD_LEN] = '\0';
            (*words_cnt)++;
            word = strtok(NULL, SEPARATORS);
        }
    }
    else
        line[0] = '\0';
}

void create_new_line(char words[MAX_WORDS_COUNT][WORD_LEN + 1], char new_line[LINE_LEN + 1], size_t *words_cnt, size_t *new_words_cnt)
{
    new_line[0] = '\0';
    char new_word[WORD_LEN + 1];
    for (int i = *words_cnt - 2; i >= 0; i--)
    {
        if (strcmp(words[i], words[*words_cnt - 1]) != 0)
        {
            del_first_letter_occurrenses(words[i], new_word);
            strncat(new_line, new_word, WORD_LEN + 1);
            if (i != 0)
                strcat(new_line, " ");
            (*new_words_cnt)++;
        }
    }
}

void del_first_letter_occurrenses(char *word, char *new_word)
{
    size_t i = 0;
    size_t new_i = 0;
    new_word[new_i++] = word[i++];
    while (word[i])
    {
        if (word[i] != word[0])
            new_word[new_i++] = word[i];
        i++;
    }
    new_word[new_i] = '\0';
}

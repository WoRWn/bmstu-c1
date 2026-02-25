#ifndef DEFINES_H
#define DEFINES_H

enum exit_codes
{
    OK_EXIT_CODE,
    ZERO_FLAG_EXIT_CODE = 102
};

enum lims
{
    STR_CNT = 4,
    STR_LIM = 100,
    ARR_LIM = 3
};

enum flags
{
    STR_FLAG,
    NUM_FLAG
};

typedef union
{
    char line[STR_LIM];
    int arr[ARR_LIM];
} buffer_t;

typedef struct
{
    int flag;
    buffer_t buffer;
} data_t;

#endif

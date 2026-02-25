#ifndef DEFINES_H
#define DEFINES_H

enum exit_codes
{
    OK_EXIT_CODE,
    FILE_NOT_FOUND_EXIT_CODE,
    INVALID_DATA_EXIT_CODE,
    FILE_NOT_CREATED_EXIT_CODE,
    EMPTY_CREATED_FILE_EXIT_CODE,
    INVALID_ARGS_EXIT_CODE = 53
};

enum length_limits
{
    NAME_LEN = 10,
    SURNAME_LEN = 25,
    GRADES_CNT = 4
};

typedef struct
{
    char surname[SURNAME_LEN + 1];
    char name[NAME_LEN + 1];
    unsigned grades[GRADES_CNT];
} student_t;

#define STUDENT_SIZE sizeof(student_t)

#endif

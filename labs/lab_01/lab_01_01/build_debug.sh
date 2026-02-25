#!/usr/bin/env bash

gcc -c main.c -g3 -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla
gcc main.o -o app.exe -lm

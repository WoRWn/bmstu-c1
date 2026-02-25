#!/usr/bin/env bash

clang main.c -g3 -std=c99 -fsanitize=undefined -fno-omit-frame-pointer -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -o app.exe
    
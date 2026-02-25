#!/usr/bin/env bash

gcc -c main.c -g3 -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -fprofile-arcs -ftest-coverage
gcc main.o -o app.exe -lm -fprofile-arcs -ftest-coverage
cd ./func_tests/scripts || exit
./func_tests.sh > /dev/null
cd ../..
lcov --capture --directory . --output-file coverage.info > /dev/null 2>&1
lcov --summary coverage.info

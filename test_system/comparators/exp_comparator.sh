#!/usr/bin/env bash

verbose=false
if [[ $# -gt 3 ]]; then
    exit 2
elif [[ $# -lt 2 ]]; then
    exit 2
elif [[ $# == 3 ]]; then
    if [[ $3 == "-v" ]]; then
        verbose=true
    else
        exit 2
    fi
fi

if ! [[ -f $1 ]]; then
    if $verbose; then
        echo "Файл 1 не найден"
    fi
    exit 2
elif ! [[ -f $2 ]]; then
    if $verbose; then
        echo "Файл 2 не найден"
    fi
    exit 2
fi

num_arr1=()
num_arr2=()

while IFS= read -r line; do
    for item in $line; do
        if [[ $item =~ ^[+-]?[0-9][0-9]*([.][0-9][0-9]*)?([eE][+-]?[0-9][0-9]*)?$ ]]; then
            num_arr1+=("$item")
        fi
    done
done <"$1"

while IFS= read -r line; do
    for item in $line; do
        if [[ $item =~ ^[+-]?[0-9][0-9]*([.][0-9][0-9]*)?([eE][+-]?[0-9][0-9]*)?$ ]]; then
            num_arr2+=("$item")
        fi
    done
done <"$2"

if $verbose; then
    echo "Файл 1: ${num_arr1[*]}"
    echo "Файл 2: ${num_arr2[*]}"
fi

if [[ ${#num_arr1[@]} -ne ${#num_arr2[@]} ]]; then
    if $verbose; then
        echo "Разное количество чисел в файлах"
    fi
    exit 1
else
    for ((i = 0; i < ${#num_arr1[@]}; i++)); do
        if [[ ${num_arr1[$i]} != "${num_arr2[$i]}" ]]; then
            if $verbose; then
                echo "Числа ${num_arr1[$i]} и ${num_arr2[$i]} не совпадают"
            fi
            exit 1
        fi
    done
fi

if $verbose; then
    echo "Числа в текстах совпадают"
fi
exit 0

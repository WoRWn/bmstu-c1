#!/usr/bin/env bash

verbose=false
if [[ $1 == "-v" ]]; then
    verbose=true
fi
flag=false
pos_tests_passed=0
pos_tests_count=0
counter=0
for num in {01..20}; do
    in_file="../data/pos_${num}_in_file.txt"
    out_file="../data/pos_${num}_out.txt"
    if [[ ! -e $in_file ]]; then
        break
    fi
    if [[ ! -e $out_file ]]; then
        break
    fi
    ./pos_case.sh "$in_file" "$out_file"
    rc=$?
    if [[ $rc -eq 0 ]]; then
        pos_tests_passed=$((pos_tests_passed + 1))
        if $verbose; then
            echo "[+] Позитивный тест $num пройден."
        fi
    else
        flag=true
        if $verbose; then
            echo "[-] Позитивный тест $num провален."
            echo "Ожидалось:"
            cat "$out_file"
            echo
            echo "Вывод:"
            cat out.txt
        fi
    fi
    pos_tests_count=$((pos_tests_count + 1))
    counter=$((counter + 1))
done

echo "Позитивных тестов пройдено:" $pos_tests_passed"/"$pos_tests_count

neg_tests_passed=0
neg_tests_count=0
for num in {01..20}; do
    file="../data/neg_${num}_in_file.txt"
    if [[ ! -e $file ]]; then
        break
    fi
    ./neg_case.sh "$file"
    rc=$?
    if [[ rc -eq 0 ]]; then
        neg_tests_passed=$((neg_tests_passed + 1))
        if $verbose; then
            echo "[+] Негативный тест $num пройден."
        fi
    else
        flag=true
        if $verbose; then
            echo "[-] Негативный тест $num провален."
        fi
    fi
    neg_tests_count=$((neg_tests_count + 1))
done

echo "Негативных тестов пройдено:" $neg_tests_passed"/"$neg_tests_count

if [[ $flag == true ]]; then
    exit 1
else
    exit 0
fi

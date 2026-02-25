#!/usr/bin/env bash

verbose=false
if [[ "$1" == "-v" ]]; then
    verbose=true
fi
flag=false
pos_tests_passed=0
pos_tests_count=0
counter=0
for file in ../data/pos_*.txt
do
    if [[ ! -e $file ]]; then
        break
    fi
    if (( counter % 2 == 0 )); then
        file1=$file
    elif (( counter % 2 == 1 )); then
        file2=$file
        ./pos_case.sh "$file1" "$file2"
        rc=$?
        if [[ $rc -eq 0 ]]; then
            pos_tests_passed=$((pos_tests_passed + 1))
            if $verbose; then
                echo "[+] Позитивный тест" $((counter / 2 + 1))" пройден."
            fi
        else
            flag=true
            if $verbose; then
                echo "[-] Позитивный тест" $((counter / 2 + 1))" провален."
            fi
        fi
        pos_tests_count=$((pos_tests_count + 1))    
    fi
    counter=$((counter + 1))
done

echo "Позитивных тестов пройдено:" $pos_tests_passed"/"$pos_tests_count

neg_tests_passed=0
neg_tests_count=0
for file in ../data/neg_*_in.txt
do
    if [[ ! -e $file ]]; then
        break
    fi
    ./neg_case.sh "$file"
    rc=$?
    if [[ rc -eq 0 ]]; then
        neg_tests_passed=$((neg_tests_passed + 1))
        if $verbose; then
                echo "[+] Негативный тест" $((neg_tests_count + 1))" пройден."
        fi
    else
        flag=true
        if $verbose; then
                echo "[-] Негативный тест" $((neg_tests_count + 1))" провален."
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

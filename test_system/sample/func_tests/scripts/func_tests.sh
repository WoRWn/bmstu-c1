#!/usr/bin/env bash

pos_passed=0
pos_cnt=0

for input in ../data/pos_*_in.txt; do
    num=$(printf "%02d" $((pos_cnt + 1)))
    output="../data/pos_${num}_out.txt"
    args="../data/pos_${num}_args.txt"
    if [[ ! -f $input ]]; then
        break
    fi
    if [[ ! -f $args ]]; then
        args=""
    fi
    ./pos_case.sh "$input" "$output" "$args"
    rc=$?
    if [[ $rc -eq 0 ]]; then
        ((pos_passed++))
        echo "[+] Позитивный тест $num пройден."
    else
        echo "[-] Позитивный тест $num провален."
    fi
    ((pos_cnt++))
done

echo "Позитивных тестов пройдено:" $pos_passed"/"$pos_cnt

neg_passed=0
neg_cnt=0

for input in ../data/neg_*_in.txt; do
    num=$(printf "%02d" $((neg_cnt + 1)))
    args="../data/neg_${num}_args.txt"
    if [[ ! -f $input ]]; then
        break
    fi
    if [[ ! -f $args ]]; then
        args=""
    fi
    ./neg_case.sh "$input" "$args"
    rc=$?
    if [[ $rc -eq 0 ]]; then
        ((neg_passed++))
        echo "[+] Негативный тест $num пройден."
    else
        echo "[-] Негативный тест $num провален."
    fi
    ((neg_cnt++))
done

echo "Негативных тестов пройдено:" $neg_passed"/"$neg_cnt

if [[ $pos_passed -eq $pos_cnt && $neg_passed -eq $neg_cnt ]]; then
    exit 0
else
    exit 1
fi

#!/usr/bin/env bash

root_dir=$1
comparator_type=$2
pos_tests_file=$3
neg_tests_file=$4
cp -r ./sample/* "$root_dir"
cp ./readme.md "$root_dir/func_tests"
if [[ $comparator_type == "int" ]]; then
    cp ./comparators/int_comparator.sh "$root_dir"/func_tests/scripts/
    mv "$root_dir"/func_tests/scripts/int_comparator.sh "$root_dir"/func_tests/scripts/comparator.sh
elif [[ $comparator_type == "string" ]]; then
    cp ./comparators/string_comparator.sh "$root_dir"/func_tests/scripts/
    mv "$root_dir"/func_tests/scripts/string_comparator.sh "$root_dir"/func_tests/scripts/comparator.sh
elif [[ $comparator_type == "float" ]]; then
    cp ./comparators/float_comparator.sh "$root_dir"/func_tests/scripts/
    mv "$root_dir"/func_tests/scripts/float_comparator.sh "$root_dir"/func_tests/scripts/comparator.sh
elif [[ $comparator_type == "exp" ]]; then
    cp ./comparators/exp_comparator.sh "$root_dir"/func_tests/scripts/
    mv "$root_dir"/func_tests/scripts/exp_comparator.sh "$root_dir"/func_tests/scripts/comparator.sh
fi

chmod +x "$root_dir"/*.sh
chmod +x "$root_dir"/func_tests/scripts/*.sh

mkdir "./sample/func_tests/data"

perl -ne '
    if (/START_IN/ && $count_in<9) { $flag = 1; $count_in++; open(OUTPUT, ">", "./sample/func_tests/data/pos_0${count_in}_in.txt"); next; } 
    if (/START_IN/ && $count_in>=9) { $flag = 1; $count_in++; open(OUTPUT, ">", "./sample/func_tests/data/pos_${count_in}_in.txt"); next; }
    if (/END_IN/) { $flag = 0; close(OUTPUT); next; }
    if (/START_OUT/ && $count_out<9) { $flag = 1; $count_out++; open(OUTPUT, ">", "./sample/func_tests/data/pos_0${count_out}_out.txt"); next; } 
    if (/START_OUT/ && $count_out>=9) { $flag = 1; $count_out++; open(OUTPUT, ">", "./sample/func_tests/data/pos_${count_out}_out.txt"); next; }
    if (/END_OUT/) { $flag = 0; close(OUTPUT); next; }
    if ($flag) { print OUTPUT $_; next; } 
' "$pos_tests_file"

perl -ne '
    if (/START/ && $count<9) { $flag = 1; $count++; open(OUTPUT, ">", "./sample/func_tests/data/neg_0${count}_in.txt"); next; } 
    if (/START/ && $count>=9) { $flag = 1; $count++; open(OUTPUT, ">", "./sample/func_tests/data/neg_${count}_in.txt"); next; }
    if (/END/) { $flag = 0; close(OUTPUT); next; }
    if ($flag) { print OUTPUT $_; } 
' "$neg_tests_file"

mv ./sample/func_tests/data "$root_dir"/func_tests

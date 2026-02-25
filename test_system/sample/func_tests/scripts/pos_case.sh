#!/usr/bin/env bash

run_app() {
    local out=$1
    ./app.exe "${args[@]}" <"$input" >"$out"
    return $?
}

comp_out() {
    local out=$1
    func_tests/scripts/comparator.sh "$out" "$output"
    return $?
}

comp_file_out() {
    local work_f=$1
    func_tests/scripts/comparator.sh "$work_f" "$output_f"
    return $?
}

input=$(realpath "$1")
output=$(realpath "$2")
args_f=$(realpath "$3")
input_f="${input%.txt}_file.txt"
output_f="${output%.txt}_file.txt"
IFS=$' \t\n' read -r -a args <<<"$(<"$args_f")"
cd ../..
filename=$(basename "$input")
mkdir -p "func_tests/data/out"
res="func_tests/data/out/${filename%_in.txt}_res.txt"
file_res="func_tests/data/out/${filename%_in.txt}_file_res.txt"
txt_cnt=$(grep -o '\.txt' "$args_f" | wc -l)
bin_cnt=$(grep -o '\.bin' "$args_f" | wc -l)
if [[ $bin_cnt -eq 1 ]]; then
    work_f=$(grep -o '[^ ]*\.bin' "$args_f" | head -1)
    ./app.exe import "$input_f" "${work_f}"
    run_app "$res"
    rc=$?
    comp_out "$res"
    comp=$?
    ./app.exe export "$work_f" "$file_res"
    comp_file_out "$file_res"
    comp_f=$?
elif [[ $bin_cnt -eq 2 ]]; then
    work_input_f=$(grep -o '[^ ]*\.bin' "$args_f" | head -1)
    work_output_f=$(grep -o '[^ ]*\.bin' "$args_f" | tail -1)
    ./app.exe import "$input_f" "${work_input_f}"
    run_app "$res"
    rc=$?
    comp_out "$res"
    comp=$?
    ./app.exe export "$work_output_f" "$file_res"
    comp_file_out "$file_res"
    comp_f=$?
elif [[ $txt_cnt -eq 1 ]]; then
    work_f=$(grep -o '[^ ]*\.txt' "$args_f" | head -1)
    cp "$input_f" "$work_f"
    run_app "$res"
    rc=$?
    comp_out "$res"
    comp=$?
    cp "$work_f" "$file_res"
    comp_file_out "$file_res"
    comp_f=$?
elif [[ $txt_cnt -eq 2 ]]; then
    work_input_f=$(grep -o '[^ ]*\.txt' "$args_f" | head -1)
    work_output_f=$(grep -o '[^ ]*\.txt' "$args_f" | tail -1)
    cp "$input_f" "$work_input_f"
    run_app "$res"
    rc=$?
    comp_out "$res"
    comp=$?
    cp "$work_output_f" "$file_res"
    comp_file_out "$file_res"
    comp_f=$?
else
    run_app "$res"
    rc=$?
    comp_out "$res"
    comp=$?
    comp_f=0
fi
if [[ $rc -eq 0 && $comp -eq 0 && $comp_f -eq 0 ]]; then
    exit 0
else
    exit 1
fi

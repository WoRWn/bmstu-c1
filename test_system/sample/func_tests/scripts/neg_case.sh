#!/usr/bin/env bash

run_app() {
    local out=$1
    ./app.exe "${args[@]}" <"$input" >"$out"
    return $?
}

input=$(realpath "$1")
args_f=$(realpath "$2")
input_f="${input%.txt}_file.txt"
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
    ./app.exe export "$work_f" "$file_res"
elif [[ $bin_cnt -eq 2 ]]; then
    work_input_f=$(grep -o '[^ ]*\.bin' "$args_f" | head -1)
    work_output_f=$(grep -o '[^ ]*\.bin' "$args_f" | tail -1)
    ./app.exe import "$input_f" "${work_input_f}"
    run_app "$res"
    rc=$?
    ./app.exe export "$work_output_f" "$file_res"
elif [[ $txt_cnt -eq 1 ]]; then
    work_f=$(grep -o '[^ ]*\.txt' "$args_f" | head -1)
    cp "$input_f" "$work_f"
    run_app "$res"
    rc=$?
    cp "$work_f" "$file_res"
elif [[ $txt_cnt -eq 2 ]]; then
    work_input_f=$(grep -o '[^ ]*\.txt' "$args_f" | head -1)
    work_output_f=$(grep -o '[^ ]*\.txt' "$args_f" | tail -1)
    cp "$input_f" "$work_input_f"
    run_app "$res"
    rc=$?
    cp "$work_output_f" "$file_res"
else
    run_app "$res"
    rc=$?
fi

if [[ $rc -ne 0 ]]; then
    exit 0
else
    exit 1
fi

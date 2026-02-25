#!/usr/bin/env bash

stream_in=$1
stream_out_expect=$2
args_file=$3

original_dir=$(pwd)

stream_in_abs=$(realpath "$stream_in")
stream_out_expect_abs=$(realpath "$stream_out_expect")
if [[ -f $args_file ]]; then
    args_file_abs=$(realpath "$args_file")
fi

test_name=$(basename "$stream_in" | sed 's/_in.txt//')
temp_dir=$(dirname "$stream_in_abs")/temp_${test_name}
mkdir -p "$temp_dir"

cd ../..

if [[ -f "${stream_in_abs%.*}_file.txt" ]]; then
    input_bin=$(echo "${stream_in_abs%.*}_file.txt" | sed 's/_file.txt/.bin/')
    ./app.exe import "${stream_in_abs%.*}_file.txt" "$input_bin"
fi

exit_code=0
comparator_exit_code=0

if [[ -f $args_file_abs ]]; then
    args=$(cat "$args_file_abs")

    if echo "$args" | grep -q '\.bin\>.*\.bin\>'; then
        output_bin=$(echo "$args" | grep -o '[^ ]*\.bin' | tail -1)
        input_bin=$(echo "$args" | grep -o '[^ ]*\.bin' | head -1)

        ./app.exe $args <"$stream_in_abs" >"${temp_dir}/output.txt"
        exit_code=$?

        if [[ -f $output_bin ]]; then
            ./app.exe export "$output_bin" "${temp_dir}/output_exported.txt"
            bash "${original_dir}/comparator.sh" "${stream_out_expect_abs%.*}_file.txt" "${temp_dir}/output_exported.txt"
            file_comparator_exit_code=$?
        else
            file_comparator_exit_code=1
        fi

    # elif echo "$args" | grep -q '\.bin\>'; then
    #     modified_bin=$(echo "$args" | grep -o '[^ ]*\.bin')

    #     cp "$modified_bin" "${modified_bin}.orig"

    #     ./app.exe $args <"$stream_in_abs" >"${temp_dir}/output.txt"
    #     exit_code=$?

    #     ./app.exe export "$modified_bin" "${temp_dir}/output_exported.txt"
    #     bash "${original_dir}/comparator.sh" "${stream_out_expect_abs%.*}_file.txt" "${temp_dir}/output_exported.txt"
    #     file_comparator_exit_code=$?

    #     mv "${modified_bin}.orig" "$modified_bin"
    else

        ./app.exe $args <"$stream_in_abs" >"${temp_dir}/output.txt"
        exit_code=$?
        file_comparator_exit_code=0
    fi

    if [[ -f $stream_out_expect_abs ]] && [[ -s $stream_out_expect_abs ]]; then
        bash "${original_dir}/comparator.sh" "$stream_out_expect_abs" "${temp_dir}/output.txt"
        stdout_comparator_exit_code=$?
    else
        stdout_comparator_exit_code=0
    fi

    comparator_exit_code=$((file_comparator_exit_code + stdout_comparator_exit_code))

else
    ./app.exe <"$stream_in_abs" >"${temp_dir}/output.txt"
    exit_code=$?

    if [[ -f $stream_out_expect_abs ]]; then
        bash "${original_dir}/comparator.sh" "$stream_out_expect_abs" "${temp_dir}/output.txt"
        comparator_exit_code=$?
    fi
fi

cd "$original_dir"

if [[ $exit_code -eq 0 ]] && [[ $comparator_exit_code -eq 0 ]]; then
    exit 0
else
    exit 1
fi

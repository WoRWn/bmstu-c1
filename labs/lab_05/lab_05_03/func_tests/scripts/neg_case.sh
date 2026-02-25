#!/usr/bin/env bash

stream_in=$1
args_file=$2

if [[ -f "${stream_in%.*}_file.txt" ]]; then
    input_bin=$(echo "${stream_in%.*}_file.txt" | sed 's/_file.txt/.bin/')
    ../../app.exe import "${stream_in%.*}_file.txt" "$input_bin"
fi

if [[ -f "$args_file" ]]; then
    args=$(cat "$args_file")
    ../../app.exe $args < "$stream_in" > /dev/null
else
    ../../app.exe < "$stream_in" > /dev/null
fi
exit_code=$?

if [[ $exit_code -ne 0 ]]; then
    exit 0
else
    exit 1
fi
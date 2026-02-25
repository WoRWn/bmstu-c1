#!/usr/bin/env bash

../../app.exe < "$1" > out.txt
rc=$?
if [[ $rc -ne 0 ]]; then
    exit 0
else
    exit 1
fi

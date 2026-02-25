#!/usr/bin/env bash

../../app.exe <"$1" >out.txt
rc=$?
./comparator.sh "$2" out.txt
comparation=$?
if [[ $rc -eq 0 && $comparation -eq 0 ]]; then
    exit 0
else
    exit 1
fi

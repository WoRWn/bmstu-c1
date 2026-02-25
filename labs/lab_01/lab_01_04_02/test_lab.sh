#!/usr/bin/env bash

flag=true

./build_debug_asan.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    echo "[-] Адресный санитайзер обнаружил ошибку."
    flag=false
else
    echo "[+] Адресный санитайзер ошибок не обнаружил."
fi

./build_debug_msan.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    echo "[-] Санитайзер памяти обнаружил ошибку."
    flag=false
else
    echo "[+] Санитайзер памяти ошибок не обнаружил."
fi

./build_debug_ubsan.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    echo "[-] Санитайзер неопределенного поведения обнаружил ошибку."
    flag=false
else
    echo "[+] Санитайзер неопределенного поведения ошибок не обнаружил."
fi

./check_scripts.sh
rc=$?
if [[ $rc -ne 0 ]]; then
    echo "[-] В скриптах были обнаружены ошибки."
    flag=false
else
    echo "[+] В скриптах ошибок обнаружено не было."
fi

./build_release.sh
echo $'\nФункциональное тестирование:'
cd ./func_tests/scripts || exit
./func_tests.sh -v
cd ../..

echo $'\nАнализ покрытия кода:'
./collect_coverage.sh

./clean.sh

if $flag; then
    exit 0
else 
    exit 1
fi

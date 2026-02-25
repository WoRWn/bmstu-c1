# Автоматическая подгрузка тестовой системы

Для упрощения формирования тестовых систем для лаборатоных работ был создан скрипт __test_system.sh__ который подгрузит:
- тестовую систему из папки-шаблона __sample__;
- компаратор для сравнения текстовых файлов из папки __comparators__
- создаст входные и эталонные выходные файлы для позитивного тестирования из файла __pos_tests.txt__;
- создаст входные файлы для негативного тестирования из файла __neg_tests.txt__.

В папке должен заранее находиться только файл __main.c__. Добавлять данные нужно будет только в файлы тестов и в __readme.md__.

### Команда:

> test_system.sh <span style="color:grey">folder</span> comparator_type <span style="color:grey">pos_tests_file</span> neg_tests_file

### Код скрипта:

```bash
#!/usr/bin/env bash

root_dir=$1
comparator_type=$2
pos_tests_file=$3
neg_tests_file=$4
cp -r ./sample/* $root_dir
if [[ "$comparator_type" == "int" ]]; then
    cp ./comparators/int_comparator.sh $root_dir/func_tests/scripts/
    mv $root_dir/func_tests/scripts/int_comparator.sh $root_dir/func_tests/scripts/comparator.sh
elif [[ "$comparator_type" == "string" ]]; then
    cp ./comparators/string_comparator.sh $root_dir/func_tests/scripts/
    mv $root_dir/func_tests/scripts/string_comparator.sh $root_dir/func_tests/scripts/comparator.sh
elif [[ "$comparator_type" == "float" ]]; then
    cp ./comparators/float_comparator.sh $root_dir/func_tests/scripts/
    mv $root_dir/func_tests/scripts/float_comparator.sh $root_dir/func_tests/scripts/comparator.sh
elif [[ "$comparator_type" == "exp" ]]; then
    cp ./comparators/exp_comparator.sh $root_dir/func_tests/scripts/
    mv $root_dir/func_tests/scripts/exp_comparator.sh $root_dir/func_tests/scripts/comparator.sh
fi

chmod +x $root_dir/*.sh
chmod +x $root_dir/func_tests/scripts/*.sh

mkdir "./sample/func_tests/data"


perl -ne '
    if (/START_IN/ && $count_in<9) { $flag = 1; $count_in++; open(OUTPUT, ">", "./sample/func_tests/data/pos_0${count_in}_in.txt"); next; } 
    if (/START_IN/ && $count_in>=9) { $flag = 1; $count_in++; open(OUTPUT, ">", "./sample/func_tests/data/pos_${count_in}_in.txt"); next; }
    if (/END_IN/) { $flag = 0; close(OUTPUT); next; }
    if (/START_OUT/ && $count_out<9) { $flag = 1; $count_out++; open(OUTPUT, ">", "./sample/func_tests/data/pos_0${count_out}_out.txt"); next; } 
    if (/START_OUT/ && $count_out>=9) { $flag = 1; $count_out++; open(OUTPUT, ">", "./sample/func_tests/data/pos_${count_out}_out.txt"); next; }
    if (/END_OUT/) { $flag = 0; close(OUTPUT); next; }
    if ($flag) { print OUTPUT $_; next; } 
' "$3"

perl -ne '
    if (/START/ && $count<9) { $flag = 1; $count++; open(OUTPUT, ">", "./sample/func_tests/data/neg_0${count}_in.txt"); next; } 
    if (/START/ && $count>=9) { $flag = 1; $count++; open(OUTPUT, ">", "./sample/func_tests/data/neg_${count}_in.txt"); next; }
    if (/END/) { $flag = 0; close(OUTPUT); next; }
    if ($flag) { print OUTPUT $_; } 
' "$4"

mv ./sample/func_tests/data $root_dir/func_tests
```

### Ключи компараторов comparator_type:
- int - компаратор для сравнения целых чисел (int_comparator.sh);
- string - компаратор для сравнения текста после вхождения подстроки "Результат:" (string_comparator.sh);
- float - компаратор для сравнения целых чисел и ЧПТ (float_comparator.sh);
- exp - компаратор для сравнения целых чисел, ЧПТ и чисел в экспоненциальной записи (exp_comparator.sh);

### Формат файла pos_tests
```
START_IN
тест 1  -> pos_01_in.txt
END_IN

START_OUT
тест 1  -> pos_01_out.txt
END_OUT

START_IN
тест 2  -> pos_02_in.txt
END_IN

START_OUT
тест 2  -> pos_02_out.txt
END_OUT
...
```

### Формат файла  neg_tests
```
START
тест 1  -> neg_01_in.txt
END

START
тест 2  -> neg_02_in.txt
END
...
```

### Структура папки-шаблона:

```
sample 
├── build_debug.sh 
├── build_debug_asan.sh 
├── build_debug_msan.sh 
├── build_debug_ubsan.sh 
├── build_release.sh
├── check_scripts.sh
├── clean.sh 
├── collect_coverage.sh
├── test_lab.sh
├── func_tests 
│   ├── data
│   │   ├── neg_01_in.txt 
│   │   ├── neg_01_out.txt 
│   │   ├── ...
│   │   ├── pos_01_in.txt
│   │   ├── pos_01_out.txt 
│   │   ├── pos_02_in.txt 
│   │   ├── pos_02_out.txt 
│   │   └── ...
│   ├── readme.md 
│   └── scripts 
│       ├── comparator.sh
│       ├── func_tests.sh 
│       ├── neg_case.sh 
│       └── pos_case.sh  
```

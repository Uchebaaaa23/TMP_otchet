
#!/bin/sh
# Создаёт набор тестовых файлов для проверки сканера
set -e

SIG='\115\132\220\000\336\300\336'  # 4D 5A 90 00 DE C0 DE

rm -rf testdata
mkdir -p testdata/sub

printf 'Hello, world!\n' > testdata/clean.txt
head -c 10000 /dev/urandom > testdata/random.bin
: > testdata/empty.bin

# Первые 6 байтов сигнатуры
printf '\115\132\220\000\336\300' > testdata/partial.bin

printf "$SIG" > testdata/exact.bin

{
    head -c 5000 /dev/zero
    printf "$SIG"
    head -c 100 /dev/zero
} > testdata/infected.bin

# Сигнатура после двух первых байтов самой сигнатуры
printf "xx\115\132$SIG" > testdata/tricky.bin

printf "$SIG" > testdata/noaccess.bin
chmod 000 testdata/noaccess.bin

printf "$SIG" > testdata/sub/hidden.bin

# Файл размером 1 МиБ + 1 байт
head -c 1048577 /dev/zero > testdata/large.bin

echo "Test data created in ./testdata"

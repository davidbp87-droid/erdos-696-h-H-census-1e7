#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o main main.c -lm
nice -n 10 ./main 10000000 > results.txt
nice -n 10 ./main 20000 > small.txt
cat results.txt
python3 verify.py

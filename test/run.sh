#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
K=${KERNEL:-../../kernel}
P=$K/portable/ThirdParty/GCC/Posix
B=$(mktemp -d)
trap 'rm -rf "$B"' EXIT
flags=(-I. -I"$K/include" -I"$P" -pthread -O1)
for file in "$K"/{tasks,list,queue}.c "$K/portable/MemMang/heap_3.c" "$P/port.c" "$P/utils/wait_for_event.c"; do
  gcc "${flags[@]}" -c "$file" -o "$B/$(basename "$file").o"
done
mkdir -p ../results
run(){
  g++ -std=c++11 "${flags[@]}" -DMODE=$2 -DEND_TICK=$3 host.cpp "$B"/*.o -x c++ ../Lab$1/Lab$1.ino -o "$B/$1-$2"
  timeout 25 "$B/$1-$2" > "../results/$1-$2.txt" &
  jobs_list+=($!)
}
jobs_list=()
for mode in 0 1; do
  run 01 $mode 321
  run 02 $mode 195
  run 04 $mode 143
  run 05 $mode 171
  run 09 $mode 120
done
for mode in 0 1 2 3; do run 03 $mode 125; done
for lab in 06 07 08; do run $lab 0 100; done
for job in "${jobs_list[@]}"; do wait "$job"; done
python3 verify.py

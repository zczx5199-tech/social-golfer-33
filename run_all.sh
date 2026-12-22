#!/usr/bin/env bash
# NEW FILE. Reproduces every computational claim. Usage: ./run_all.sh [quick|full]   (default quick)
# Needs bash, Python 3.8+ and a C++17 compiler. Override with CXX="clang++" or PYTHON="python3.11".
# Writes only into ./run_output ; the shipped logs in 03_logs are never touched.
set -euo pipefail
cd "$(dirname "$0")"; MODE=${1:-quick}; CXX=${CXX:-g++}; PY=${PYTHON:-python3}
OUT=run_output; mkdir -p $OUT/bin; FL="-O3 -march=native -std=c++17 -w -I 02_new_code/compat"
OV=01_original_files/linked_computer_vm; OC=01_original_files/cloud_container
say(){ echo; echo "== $*"; }
say "0. checksums of the shipped original files"; $PY 02_new_code/check_sums.py
say "1. published schedule, checked by the original verification program"
$PY $OC/verify_schedule.py $OC/schedule_33_8rounds.csv
say "2. independent complete enumeration (new program)"
$CXX $FL 02_new_code/join44.cpp -o $OUT/bin/join44; $OUT/bin/join44 $OUT/join44_solutions.txt
say "3. discovery command: original source, original input, original 5 s limit per instance"
$CXX $FL $OV/ex.cpp -o $OUT/bin/ex; $OUT/bin/ex $OV/Z8.txt 5 > $OUT/discovery_rerun.log; grep sols $OUT/discovery_rerun.log
say "4. validity, equivalence of the solutions, automorphism group"
$PY 02_new_code/analyse_solutions.py $OUT/discovery_rerun.log $OUT/join44_solutions.txt $OC/schedule_33_8rounds.csv $OUT/solutions
say "5. the number of printed solutions depends on the random generator, the equivalence class does not"
sed 's/rng(1)/rng(getenv("SEED")?atoi(getenv("SEED")):1)/' $OV/ex.cpp > $OUT/ex_seed.cpp; $CXX $FL $OUT/ex_seed.cpp -o $OUT/bin/ex_seed
for s in 1 2 3 4 5 6 7 8 9 10; do SEED=$s $OUT/bin/ex_seed 05_instances/Z8_rounds4+4.txt 600 > $OUT/seed_$s.log; echo "seed $s: $(grep sols $OUT/seed_$s.log)"
 $PY 02_new_code/analyse_solutions.py $OUT/seed_$s.log $OUT/join44_solutions.txt $OC/schedule_33_8rounds.csv - | grep 'isomorphic to the published one' | sed -n 1p; done
if [ "$MODE" = full ]; then
 say "6. all Z8 and all Q8 actions, run to completion (a few minutes)"
 $OUT/bin/ex $OV/Z8.txt 7200 > $OUT/Z8_all_complete.log; grep sols $OUT/Z8_all_complete.log
 $OUT/bin/ex $OV/Q8.txt 7200 > $OUT/Q8_all_complete.log; grep sols $OUT/Q8_all_complete.log
 say "7. first, unsuccessful searches: original program reg8, regular action on the rounds"
 $CXX $FL $OC/reg8.cpp -o $OUT/bin/reg8
 for k in 0:z8 1:q8; do $OUT/bin/reg8 ${k%%:*} 2> $OUT/reg8_${k##*:}.err; echo "exit 0" >> $OUT/reg8_${k##*:}.err; cmp $OUT/reg8_${k##*:}.err $OC/${k##*:}.err && echo "${k##*:}: output identical to the original log"; done
fi
say "finished"

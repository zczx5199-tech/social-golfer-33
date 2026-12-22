# Provenance: what is original, what is not

NEW FILE. Times are UTC. The chat's local time was UTC-7, so 04:45 UTC on 22 December 2026 was 21:45 on 21 December.

## 1. Labels used in this package

- **ORIGINAL**: the file as it existed during the research, byte for byte.
- **ORIGINAL RECORD, exported later**: code and output recorded at the time by the compute service, exported afterwards.
- **TRANSCRIPT**: copied from the conversation because no file had been saved.
- **RERUN**: output produced after the discovery, for this package.
- **NEW**: written after the discovery, for this package.

MANIFEST.md gives the label and SHA-256 of every file.

## 2. What happened

| time (UTC) | event | evidence |
|---|---|---|
| 04:45 | The user posed the problem in the chat | conversation |
| 04:47 | `reg8.cpp` written, compiled and run for Z8 and Q8 | file, logs |
| 04:48:01 / 04:48:36 | Z8 / Q8 regular searches end, 0 solutions | `z8.err`, `q8.err` |
| 04:49-04:51 | `sa.cpp`: 8 short annealing runs, none reached 0 | file; output only as a transcript |
| 04:54:16 | `ex.cpp`, `act.py` and the group actions written on the linked computer. The first compilation failed (missing C++ headers) | files, cell record |
| 04:56:00-04:57:42 | `ex2.cpp` made, compiled, and run on Z8, Q8, Z6: **the discovery** | files, cell record |
| 04:58:06 | Schedule retyped from the output, checked by a separate program, saved | `schedule_33_8rounds.csv`, `verify_schedule.py` |
| from 05:14 | This package, version 1.0: reruns, new programs, documents | 02, 03, 04, 05 |
| 06:24 | The user reported that the hand check was complete | conversation only; the notes are not included and Claude has not seen them |
| from 06:27 | Version 1.1: documents updated, HAND_CHECK.md added | MANIFEST.md |
| 22 December | The user published version 1.1 on Zenodo | screenshot of the record in the chat |
| 11:16 | The user passed on ChatGPT's observation about 32 people; version 1.2 made | `04_solutions/schedule_32_8rounds.csv`, `02_new_code/verify_32.py` |

## 3. Original parameters and seeds

**Discovery run** (linked computer, one cell):

```
python -m ziglang c++ -O3 -march=native ex2.cpp -o ex        (ziglang 0.17.1 = clang 22.1.8)
for g in Z8 Q8 Z6; do timeout 100 ./ex $g.txt 5 ; done
```

- `ex2.cpp` is `ex.cpp` with the single line `#include <bits/stdc++.h>` replaced by standard headers.
- 5 = time limit in seconds per group action.
- Random generator: `std::mt19937_64`, fixed seed 1, not reset between actions. It is used only to pick generators for symmetry reduction.
- The solution came from the second action in `Z8.txt`, `Z8:r0.2.0.0:p4.0.0.1` (two round orbits of length 4; four people orbits of length 8 and one fixed person).
- Hit the 5 s limit in that run: both Q8 actions with rounds 8 and 4+4, and three Z6 actions. The line for the regular Z8 action is lost (see section 5).

**First searches** (cloud container): `g++ -O3 -march=native reg8.cpp -o reg8`; `timeout 3000 ./reg8 0` and `./reg8 1`. No randomness.

**Annealing** (cloud container): seed 1, temperatures 0.6 to 0.12, 2e7 proposals per restart, 22 s per mode. See `03_logs/transcribed_annealing_output.txt`.

## 4. Why a rerun may print 8 solutions instead of 16

In `Z8.txt` the first action is stopped after 5 s of wall-clock time. How far it gets decides how many random numbers have been drawn when the second action starts. That changes which stabiliser subgroup is found, and so how many equivalent copies are printed. With the original binary, one rerun reproduced the recorded summary exactly (16 solutions, 47,375 nodes). A run of the recompiled source gave 8 solutions and 23,800 nodes. Every run gave the same single equivalence class.

A run without this timing effect: `run_all.sh`, step 5, uses the action alone with a chosen seed. Seeds 1 to 10 give 8, 8, 8, 8, 8, 16, 8, 8, 16, 8 solutions. Seed 6 gives exactly the list of 16 shipped here, in the same order.

## 5. What is missing

- **The full output of the discovery run was not saved.** The cell kept only its last 6000 characters. The original record contains the last 3 schedules complete, a fragment of the one before, and the summary line "sols 16 nodes 47375". Of the 16 solutions, the 3 complete ones (solutions 14, 15, 16) are original output. Solution 14 is the published one. The list of 16 comes from the rerun of the original binary. The rerun agrees with all surviving original text and with the recorded solution and node counts (`03_logs/comparison_original_record_vs_rerun.txt`). That solutions 1 to 13 are the same as in the discovery run is therefore a well-supported inference, not a record.
- The output of the annealing runs was never saved to a file. Only a transcript exists.
- `z8.txt` and `q8.txt` (standard output of the first searches) are empty, because nothing was found. They are not included.
- No log exists of the reasoning that led to `ex.cpp`. The language model's sampling cannot be replayed, so the *creation* of the code is not reproducible. Its *results* are.
- The conversation is not included. Export it yourself if you want to archive it.

## 6. State of the execution environments when this package was made

- **Linked computer** (virtual machine under the Claude desktop app; Ubuntu 22.04, Xeon E5-2696 v4, 4 CPUs): still available. Original sources, inputs and the original executable were still on disk and are included. Their hashes were taken before packaging.
- **Cloud container** (Ubuntu 24.04, g++ 13.3.0, 2 CPUs): still available, although its compute service had restarted since. Files were intact, processes and memory were gone. Files could not be copied directly between the two machines. The six text files were therefore re-entered on the linked computer, and each was accepted only because its SHA-256 equals that of the original. They are byte-identical. Their modification times were set to the recorded ones. The compiled `reg8` and `sa` were not transferred. The notebook that the compute service kept there was not transferred either: it holds two cells, whose code and results are in `reg8.cpp`, `z8.err`, `q8.err`, `verify_schedule.py` and the CSV.
- Both environments are temporary and will not remain available. No image of either was made.

## 7. Corrections to what was said in the chat

1. "16 solutions": correct as a count of printed tables, but misleading. They are one solution up to relabelling.
2. "Z8 and Q8 symmetries have been exhausted": true only for regular action on the rounds. See MATHEMATICS.md, section 8.

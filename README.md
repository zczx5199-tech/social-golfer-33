# 33 people, 8 rounds: reproducibility package

Social Golfer Problem with adjacent group sizes, v = 33. Each round has two groups of 4 and five groups of 5, and no two people are together twice.
Version 1.2, 22 December 2026. Version 1.1 was published by the author on Zenodo: https://doi.org/10.5281/zenodo.25516307. Version 1.2 adds the 32-person schedule derived from the 33-person one, a program that checks it, and matching changes in the documents. The programs, logs and solutions of version 1.1 are unchanged.

## Results

1. An 8-round schedule exists: `04_solutions/schedule_33_8rounds.csv`.
2. 8 is the maximum (proof: MATHEMATICS.md, section 2). The proof does not depend on any program.
3. The 16 solutions reported earlier are **one** solution up to relabelling (section 7).
4. Computer-assisted: it is the only 8-round schedule, up to relabelling, with an automorphism of order 8. Whether other 8-round schedules exist is open here.

## A second result: 32 people

Person 33 is in a group of 5 in every round. Removing person 33 leaves 32 people in three groups of 4 and four groups of 5, again for 8 rounds with no pair repeated: `04_solutions/schedule_32_8rounds.csv`.

8 is the maximum here too. A round uses 3 x 6 + 4 x 10 = 58 pairs, so 9 rounds would need 522, and only 32 x 31 / 2 = 496 exist. Miller, Valkov and Abel list 7 rounds for this case. Check: `python3 02_new_code/verify_32.py`, which must end with `VALID`.

## Status of the claims

| claim | basis |
|---|---|
| the schedule is valid | proof checked by hand by the author, and two separate checking programs |
| no more than 8 rounds | counting argument, checked by hand by the author |
| the 32-person schedule is valid and 8 is the maximum | follows from the 33-person schedule by removing person 33; checked by program |
| the 16 solutions are equivalent | explicit relabellings, each checkable |
| only one schedule with an automorphism of order 8 | exhaustive search; the decisive case by two different programs, eight small cases by one |
| no schedule with a Z8 or Q8 acting regularly on the rounds | exhaustive search by two different programs |
| first 8-round schedule ever found | **not established**; see CONTRIBUTIONS.md |

**Human check.** The author reports having checked Theorem 1 completely by hand on 21 December 2026 (local time), by the four steps in HAND_CHECK.md. The computer-assisted claims were not checked by hand. No person outside the project has checked anything yet, as far as Claude knows.

## Where to find what you asked for

| request | place |
|---|---|
| 1. original source code | `01_original_files/` |
| 2. all 16 solutions | `04_solutions/all_16_solutions.txt` and `.json` (read PROVENANCE.md, section 5, on their source) |
| 3. formulation and constraints | MATHEMATICS.md, section 1 |
| 4. symmetry reduction | MATHEMATICS.md, sections 4 to 6 |
| 5. parameters, seeds, logs | PROVENANCE.md, sections 3 to 5; `01_original_files/`; `03_logs/` |
| 6. verification program | `01_original_files/cloud_container/verify_schedule.py` (original); `02_new_code/` (new) |
| 7. proof of optimality | MATHEMATICS.md, sections 2 and 3 |
| 8. are the 16 different? | MATHEMATICS.md, section 7 |
| 9. unsuccessful Z8 and Q8 searches | MATHEMATICS.md, section 8 |
| 10. reproduction | this file |
| 11. contributions | CONTRIBUTIONS.md |
| checking by hand, English and Chinese | HAND_CHECK.md |

MANIFEST.md labels every file as original, rerun, transcript or new, with its SHA-256.

## Reproduce

Check the schedule only (Python 3, nothing to install), from this folder:

```
python3 01_original_files/cloud_container/verify_schedule.py 04_solutions/schedule_33_8rounds.csv
```

It must end with `VALID`.

Everything (Linux, macOS or WSL; bash, Python 3.8+, a C++17 compiler):

```
bash run_all.sh          # about 2 minutes
bash run_all.sh full     # about 7 minutes: adds the complete Z8 and Q8 searches
```

Use another compiler with `CXX=clang++ bash run_all.sh`. Results go to `run_output/`. Both modes were tested on Ubuntu 22.04 with clang 22.1.8 only.
Optional: `pip install igraph` adds a second isomorphism method to step 4. It was run once in the cloud container and also gave a single class; no log of that is included.

The shipped log of the full run was made just before one consistency check (a connectivity test of the 512 schedules) was added to `analyse_solutions.py`; the log of the quick run is from the final programs.

What must agree with `03_logs/`: `VALID`; 397312 base rounds of each kind; 512 schedules; all isomorphic; automorphism group of order 16; no solution in any other Z8 or Q8 case; `reg8` output identical to the original logs.
What may differ: times, node counts of `ex`, and whether step 3 prints 8 or 16 solutions (PROVENANCE.md, section 4).

## Names used by `ex`

`Z8:r0.2.0.0:p4.0.0.1` means: group Z8; numbers of round orbits of length 8, 4, 2, 1; numbers of people orbits of length 8, 4, 2, 1. For Q8 there are six orbit types, of lengths 8, 4, 2, 2, 2, 1. The programs number people 0 to 32.

## Licence

The GitHub repository is released under the MIT licence; see LICENSE there. The Zenodo record states its own licence. Copyright (c) 2026 Terrance Ping Kwan Che

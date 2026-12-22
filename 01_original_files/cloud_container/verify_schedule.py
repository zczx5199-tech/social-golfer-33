"""Checks schedule_33_8rounds.csv: 33 people, 8 rounds, 2 groups of 4 + 5 groups of 5, no pair twice."""
import csv, itertools, sys
from collections import Counter
path = sys.argv[1] if len(sys.argv) > 1 else "schedule_33_8rounds.csv"
rows = list(csv.reader(open(path, encoding="utf-8-sig")))[1:]
rounds = [[list(map(int, c.split())) for c in r[1:]] for r in rows]
assert len(rounds) == 8
pairs = Counter()
for r in rounds:
    assert sorted(map(len, r)) == [4, 4, 5, 5, 5, 5, 5]
    assert sorted(p for g in r for p in g) == list(range(1, 34))
    for g in r:
        pairs.update(frozenset(p) for p in itertools.combinations(g, 2))
print("rounds:", len(rounds), "| distinct pairs:", len(pairs), "| max times any pair meets:", max(pairs.values()))
assert max(pairs.values()) == 1 and len(pairs) == 8 * 62
print("VALID")

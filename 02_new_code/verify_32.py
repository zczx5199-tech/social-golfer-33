"""NEW FILE (version 1.2). Checks 04_solutions/schedule_32_8rounds.csv: 32 people, 8 rounds, three groups of 4 and four of 5."""
import csv, itertools, os
from collections import Counter
path = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "04_solutions", "schedule_32_8rounds.csv")
rounds = [[list(map(int, c.split())) for c in r[1:]] for r in list(csv.reader(open(path, encoding="utf-8-sig")))[1:]]
pairs = Counter()
for r in rounds:
    assert sorted(map(len, r)) == [4, 4, 4, 5, 5, 5, 5] and sorted(p for g in r for p in g) == list(range(1, 33))
    for g in r:
        pairs.update(frozenset(p) for p in itertools.combinations(g, 2))
print("rounds:", len(rounds), "| distinct pairs:", len(pairs), "| max times any pair meets:", max(pairs.values()))
assert len(rounds) == 8 and max(pairs.values()) == 1 and len(pairs) == 8 * 58
print("VALID")

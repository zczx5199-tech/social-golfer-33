# Mathematics

NEW FILE, written for this package. People are numbered 1..33 in the text. The programs use 0..32 (number minus 1).

## 1. Problem

Let X be a set of 33 people. A *round* is a partition of X into 7 groups, two of size 4 and five of size 5.
A *schedule with w rounds* is a list of w rounds such that no two distinct people are in the same group in more than one round.
Question: what is the largest w? This is the case v = 33, group sizes {4, 5}, of the Social Golfer Problem with adjacent group sizes (SGA).

**0-1 formulation.** Variables x[p,r,g] in {0,1} for p in X, r = 1..w, g = 1..7, meaning "person p is in group g of round r". Let k(1) = k(2) = 4 and k(3) = ... = k(7) = 5.

1. sum over g of x[p,r,g] = 1, for every p, r;
2. sum over p of x[p,r,g] = k(g), for every r, g;
3. sum over r, g of x[p,r,g] * x[q,r,g] <= 1, for all p < q.

This was not the form given to a solver. The search used the exact-cover form of section 6.

## 2. Theorem 1: the maximum is 8

**Upper bound.** One round puts 2*C(4,2) + 5*C(5,2) = 12 + 50 = 62 pairs of people together. Pairs used by different rounds are different. There are C(33,2) = 528 pairs. So 62w <= 528, hence w <= floor(528/62) = 8 (9 rounds would need 558 pairs).

**Existence.** Section 3 gives a schedule with 8 rounds and proves by hand that it is valid. So the maximum is exactly 8. ∎

An 8-round schedule uses 8*62 = 496 pairs. Exactly **32 pairs never meet**, whatever the schedule. A person who is in a group of 4 in exactly a rounds meets 32 - a others, so never meets exactly a people.

## 3. The schedule in compact form, with a proof that can be checked by hand

Split 1..32 into four cycles A = 1..8, B = 9..16, C = 17..24, D = 25..32. Let s add 1 inside each cycle (8→1, 16→9, 24→17, 32→25) and fix 33.

| | short group | long groups L |
|---|---|---|
| Round 1 | S1 = {1,5,9,13,33} | L1 = {2,4,11,25,26}, L2 = {3,17,18,28,31}, L3 = {10,12,19,24} |
| Round 5 | S2 = {17,21,25,29,33} | L4 = {1,8,18,20,27}, L5 = {2,7,12,13,23}, L6 = {10,15,26,28} |

Round 1 consists of S1 and L, s^4(L) for L = L1, L2, L3. Round 5 consists of S2 and L, s^4(L) for L = L4, L5, L6. Then round 1+t = s^t(round 1) and round 5+t = s^t(round 5), t = 0,1,2,3. This is the published table.

*Rounds are partitions.* It suffices to look at rounds 1 and 5: written out, each contains 1..33 once, with sizes 5,5,5,5,5,4,4.

*No pair repeats.* s^4 fixes S1 and S2, so the schedule consists of the 8 images s^t(L) of each long group and the 4 images s^t(S), t = 0..3, of each short group. Take a pair {x,y} and record its class: the two cycles and the difference (position of y) - (position of x) mod 8, taken up to sign when both are in the same cycle. Every class is an orbit of s. It has 8 pairs, except difference 4 inside a cycle, which has 4, and {33, cycle}, which has 8. A pair in a long group gives the whole class once. It therefore suffices that no class arises twice from long groups and that the short groups' classes do not occur in long groups. The classes are:

| cycles | difference: source |
|---|---|
| A-A | 1:L4, 2:L1, 3:L5, 4:S1 |
| B-B | 1:L5, 2:L3, 3:L6, 4:S1 |
| C-C | 1:L2, 2:L4, 3:L3, 4:S2 |
| D-D | 1:L1, 2:L6, 3:L2, 4:S2 |
| A-B | 0:S1, 1:L1, 2:L5, 3:L5, 4:S1, 5:L5, 6:L5, 7:L1 |
| A-C | 0:L5, 1:L4, 2:L4, 3:L4, 4:L4, 5:L5, 6:L2, 7:L2 |
| A-D | 0:L1, 1:L2, 2:L4, 3:L4, 4:L2, 5:L1, 6:L1, 7:L1 |
| B-C | 1:L3, 2:L5, 3:L5, 4:L3, 6:L3, 7:L3 (**0 and 5 do not occur**) |
| B-D | 0:L6, 2:L6, 3:L6, 5:L6, 6:L1, 7:L1 (**1 and 4 do not occur**) |
| C-D | 0:S2, 1:L4, 2:L2, 3:L2, 4:S2, 5:L2, 6:L2, 7:L4 |
| 33 | A:S1, B:S1, C:S2, D:S2 |

Every entry appears once. S1 contains two pairs of each of its 8-pair classes (for example {1,9} and {5,13} for A-B, 0). Under t = 0..3 these give 2*4 = 8 different pairs. Its pairs {1,5} and {9,13} give 4 different pairs each. S2 is the same. So no pair occurs twice. ∎

The 32 pairs that never meet are the four missing classes.

## 4. Symmetry: definitions and three lemmas

An *automorphism* of a schedule is a permutation of the people that maps the set of rounds to itself. It also permutes the rounds. Two schedules are *isomorphic* (equivalent under relabelling) if a permutation of the people maps the set of rounds of one onto that of the other.

**Lemma 1.** Let an automorphism f move round r (f(r) != r). Then no two people fixed by f are in the same group of r. Hence f fixes at most 7 people.
*Proof.* If p, q are fixed and share a group G of r, they also share f(G), a group of the different round f(r). They would meet twice. ∎

**Lemma 2.** In an 8-round schedule, an automorphism of order 2 that fixes every round fixes at most 3 people.
*Proof.* Let f fix exactly m people; 33 is odd, so m is odd. Let x be moved, p fixed, and suppose they meet in a group G. Then f(G) is a group of the same round and contains p, so f(G) = G and G contains f(x). But x and f(x) meet at most once, so there is only one such group, and x meets at most 3 fixed people. Every moved x therefore never meets at least m - 3 fixed people, so (33 - m)(m - 3) <= 32. For odd m from 5 to 31 the left side is at least 56. So m <= 3. ∎

**Lemma 3.** Let G be a group of automorphisms of an 8-round schedule, isomorphic to Z8 or to the quaternion group Q8. Then G has four orbits of length 8 on the people and one fixed person.
*Proof.* G has a unique element z of order 2, and every nontrivial subgroup contains z. So a person not fixed by z has trivial stabiliser and an orbit of length 8. If z fixes m people, then m ≡ 33 ≡ 1 (mod 8). By Lemmas 1 and 2, m <= 7. So m = 1. ∎

So the action on the **people** is forced. We may take the people as four copies of G, on which G acts by left multiplication, and one point ∞ (person 33). What remains free is the action on the **rounds**: a multiset of orbits with total length 8.

- Z8: 10 actions (partitions of 8 into parts 8, 4, 2, 1).
- Q8: 17 actions, up to automorphisms of Q8.

These are the entries of `Z8.txt` and `Q8.txt`. They were generated by `act.py`, and the counts 10 and 17 were rechecked by hand.

## 5. The successful case: Z8 with the rounds in two orbits of length 4

Let s generate Z8 and z = s^4. Here z fixes every round.

1. *The group of ∞.* In a round, z fixes the group containing ∞. Its other members come in pairs {x, zx}, so its size is odd: it is {∞, a, za, b, zb}.
2. *Two different cycles.* If a and b were in one cycle, ∞ would meet 4 people of that cycle in each of the 4 rounds of the orbit, 16 meetings with 8 people. So a, b lie in different cycles i, j. Over the 4 rounds ∞ meets all of cycles i and j, so the other round orbit uses the other two cycles.
3. *Normal form.* Renaming cycles and choosing the starting point in each cycle commutes with s. So we may assume that one round contains {A1, A5, B1, B5, ∞} and one round of the other orbit contains {C1, C5, D1, D5, ∞}.
4. *The other groups.* The pairs {x, zx} of all four cycles are already used by the groups of ∞. A group without ∞ that is fixed by z would contain such a pair. So the other groups come as {G, zG}: two pairs of 5-groups and one pair of 4-groups in each base round.
5. *Condition.* There are 64 orbits of s with 8 pairs. The pairs inside each G must lie in different orbits, and no orbit may be used twice. Each base round uses 4 + 10 + 10 + 6 = 30 orbits. So a schedule is exactly a pair (R, R') of base rounds with disjoint 30-element orbit sets.

`join44.cpp` lists **all** base rounds (397,312 of each kind) and all disjoint pairs. It finds exactly **512** normalised schedules.

## 6. The discovery program `ex.cpp`

Input: a group G acting on 33 people and 8 rounds. For one representative round r of each round orbit, with stabiliser H, the schedule is determined by an H-invariant round.

- *Candidates.* H-orbits of groups B (size 4 or 5) such that for h in H, hB is B or disjoint from B, and such that the images of B cover no pair twice: (number of pairs of B in the pair orbit O) * |G| / |G_B| <= |O| for each O, where G_B is the stabiliser of B in H.
- *Exact cover.* In each representative round every person is covered once, with two 4-groups and five 5-groups. Each pair orbit is used at most once.
- *Bound.* The pair orbits already used, together with those still usable by a remaining candidate, must contain at least 496 pairs.
- *Branching.* On the (round, person) with the fewest remaining candidates.
- *Symmetry reduction.* Let C be the group of permutations of people and round labels that commute with G. C maps G-invariant schedules to G-invariant schedules of the same type. At a node, after a candidate c has been fully explored, every schedule containing any image of c under the current symmetry group is equivalent to an explored one, so the whole orbit of c is deleted. Below c, the symmetry group is replaced by a subgroup of the stabiliser of c. It is applied while more than 200 candidates remain.

*Why this loses nothing.* The candidate list at each node is closed under the symmetry group used there, because the choices made are fixed by it and only whole orbits are deleted. The stabiliser is generated by at most 12 random Schreier generators. If they generate too small a subgroup, less is deleted. The search then prints more equivalent copies, but misses no equivalence class.

## 7. Are the 16 solutions different?

**No. As mathematical objects they are one solution.** They are 16 different labelled tables, and all 16 are isomorphic to one another.

- All 120 pairs among them were tested and are isomorphic. `04_solutions/all_16_solutions.txt` gives for each one an explicit relabelling to the published schedule (solution 14), which anybody can check directly.
- All 512 schedules of section 5 are isomorphic to it as well.
- The number 16 has no mathematical meaning. It depends on the state of the program's random generator (section 6). The same program and input gave 16 in the discovery run and in one rerun, and 8 in others. See PROVENANCE.md, section 4.

**Theorem 2 (computer-assisted).** Up to relabelling there is exactly one 8-round schedule that has an automorphism of order 8.

*Proof.* By Lemma 3 the action on people is forced. For the round type 4+4, section 5 and `join44.cpp` give 512 schedules, all isomorphic. For the other 9 round types `ex.cpp` finds none (section 8). ∎

Its full automorphism group has order 16. It is the dihedral group generated by s and

t = (2 8)(3 7)(4 6)(10 16)(11 15)(12 14)(17 22)(18 21)(19 20)(23 24)(25 30)(26 29)(27 28)(31 32), with t^2 = 1 and t s t = s^-1.

Consistency check: the maps that preserve the normal form of section 5 generate a group that acts transitively on the 512 schedules.

**What this does not say.** It does not say that the 8-round schedule is unique. Schedules without an automorphism of order 8 may exist; they were not classified.

## 8. The unsuccessful Z8 and Q8 searches

The first program, `reg8.cpp`, searched **only** for schedules in which a group G = Z8 or G = Q8 permutes the 8 rounds **regularly**: one base round generates all eight.

Restrictions imposed:

1. G acts on 32 people as four copies of itself by left multiplication and fixes one person ∞. By Lemma 3 this is no loss of generality.
2. G acts regularly on the rounds. **This is a real restriction.**
3. z moves every round, so a pair {x, zx} can never be used. This removes 16 pairs. The other 512 pairs form 64 orbits of length 8, and the base round must use 62 different ones.
4. ∞ may meet each cycle at most once in the base round, because each {∞, cycle} is one orbit. Right multiplications of the four copies and permutations of the copies commute with G. So the group of ∞ may be taken as {∞, e1, e2, e3, e4} or {∞, e1, e2, e3}, where ei is the identity in copy i. These are the two "start" cases in the logs.

There was no time limit, random choice or further pruning. The search is an exact cover, branching on the person with the fewest candidates. Q8 is written as i^a j^b with i^4 = 1, j^2 = i^2, j i = i^-1 j.

| group | groups allowed | nodes | deepest level (of 7) | solutions |
|---|---|---|---|---|
| Z8 | 130,816 | 16,817,902 | 5 | 0 |
| Q8 | 144,640 | 32,784,550 | 6 | 0 |

**Conclusion that is justified:** no 8-round schedule has an automorphism group Z8 or Q8 acting regularly on the rounds. This is computer-assisted; `ex.cpp`, a different program, agrees in both cases when run to completion.

**Conclusion that is NOT justified:** "Z8 symmetry is impossible". The published schedule has a Z8 symmetry. Its rounds form two orbits of length 4 instead of one of length 8. An interim message in the chat said without qualification that the Z8 and Q8 order-8 symmetries were exhausted. That wording was too broad.

For this package the remaining actions were also run to completion with the original `ex.cpp`: all 10 Z8 actions (solutions only for 4+4) and all 17 Q8 actions (no solutions). So, computer-assisted, no 8-round schedule has an automorphism group isomorphic to Q8. Apart from the regular actions and the Z8 type 4+4, these cases rest on one program.

Not completed, and nothing is claimed about them: three Z6 cases that hit the 5 s limit, and groups S3, D4, Z4xZ2, Z2^3, V4, Z4, Z3, Z2, for which inputs were generated but no exact search was run.

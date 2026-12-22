# Statement of contributions

NEW FILE, written by Claude from what is visible in the conversation. It is a factual draft, not a legal or authorship determination. Correct it wherever you know more.

## The user

- Selected the problem and stated it: 33 people, two groups of 4 and five groups of 5, no pair together twice.
- Supplied the state of knowledge used as the starting point (7 rounds known, upper limit 8), with the reference to Miller, Valkov and Abel (2026).
- Set the goal of a complete 8-round schedule, and suggested kinds of methods: automatic scheduling, constraint programming, simulated annealing, large neighbourhood search.
- Provided the linked computer on which the solution was found.
- Checked the schedule and the upper bound by hand, following the four steps in HAND_CHECK.md. The user reported in the chat on 21 December 2026, 23:24 local time, that all steps were done. Claude has not seen the notes.
- Reported that the package had also been checked once with ChatGPT ("ChatGPT Astra"), with no problem found. Claude does not know what was checked or how. This is an AI check, not an independent human verification.
- Reported on 22 December 2026 that ChatGPT had pointed out that removing person 33 gives an 8-round schedule for 32 people, and that ChatGPT had checked both schedules with the package, with a method of its own and with the checking program of solveopenproblems.com. Claude has not seen those checks. Claude confirmed the 32-person schedule with a separate program.
- Published version 1.1 on Zenodo.
- Requested this package, and in particular asked whether the 16 solutions are really different and for the exact restrictions of the failed searches. Those questions led to the corrections in PROVENANCE.md, section 7.
- Decides on disclosure, publication and authorship, and takes responsibility for the published claims.

Apart from the hand check, the conversation shows no mathematical or programming work by the user on the solution itself. Work done outside the conversation is not visible to Claude and should be added by the user. The paper link in the first message carries the tag `utm_source=chatgpt.com`. If another AI tool was used to prepare the problem statement, that may also need disclosure.

## Claude

Claude Opus 5.6 (model ID `claude-opus-5-6`), an AI model made by Anthropic, used through the Claude app on 21 December 2026 (local time):

- chose the approach of prescribing a symmetry group and searching exhaustively;
- wrote and ran all programs (`reg8.cpp`, `sa.cpp`, `ex.cpp`, `act.py`, `verify_schedule.py`), found the schedule and checked it;
- for this package: wrote the proofs, the independent enumeration, the isomorphism analysis and all documents;
- drafted the accompanying note and publication texts at the user's request, and explained how to check the schedule by hand.

"Independent verification" here means separate programs that share no search code. They were all written by the same AI system. **The only human check so far is the author's own, and it covers Theorem 1. No person outside the project has checked the result yet, as far as Claude knows.**

## Prior work

- A. Miller, I. Valkov, R. J. R. Abel, *Combinatorial Solutions to the Social Golfer Problem and the Social Golfer Problem with Adjacent Group Sizes*, Symmetry 2026, 18(2), 269, https://doi.org/10.3390/sym18020269; preprint arXiv:2507.23376.
- The preprint's table entry for v = 33 was read through an automated page reader as: upper bound 8, achieved 7, construction RTD(5,7) minus 2 points. Check it in the current version and in the journal's supplementary material before you cite it.
- The upper bound of 8 is therefore not new. The 8-round schedule is what appears to be new.

## Priority

Only a brief web search was made; it showed no published 8-round schedule. The public challenge platform mentioned by the user was not checked. Do not state that this is the first solution without a proper literature check, ideally including a question to the authors above.

## Suggested disclosure sentence

> The 8-round schedule was found, and the accompanying programs and proofs were written, by the AI model Claude Opus 5.6 (Anthropic) in a conversation initiated and directed by the author on 21 December 2026. The author checked the schedule and the upper bound by hand and takes responsibility for the content.

Many journals do not accept an AI system as an author and require its use to be disclosed. Check the policy of the journal you choose.

# Re-run of the pair-based search for $C(18,9,3)$ (issue 1)

Status: **AI-produced computation, not peer reviewed, not checked by a human expert.** Added 2026-12-24.

In [issue 1](https://github.com/alejandrozarco/covering-numbers/issues/1), Solve Overnight describes a different case split for a
possible 15-block $(18,9,3)$ covering ([note](https://solveovernight.org/816/paper.pdf)). This folder holds a separately
written program that uses the same split. It finishes all nine profiles, finds no covering, and performs the same number of
completion searches as they report. This is further evidence for $C(18,9,3) = 16$, not a proof.

## Limits

- **No proof certificates.** The logs record what the program reported. Checking the result means running or reviewing the program.
- **Same reduction as the note.** The program was written from the note, by an AI system (Claude) that had read it, including its
  published counts. An error in the shared reduction would affect both.
- **Not independent of `m9/` in its opening count**: every degree at least 7, at most nine points of degree above 7, every pair in at
  least 3 blocks.
- **Their code was not opened or run.**
- Only AI systems have reviewed the program.

## Method

Two degree-7 points $x, y$ that share exactly 3 blocks split the 15 blocks into 3 through both, 4 through $x$ only, 4 through $y$
only and 4 through neither. The pair has a profile $(q; d_1 \ge d_2 \ge d_3)$ with $2q + d_1 + d_2 + d_3 = 5$: $q$ other points
lie in all three common blocks, and $d_i$ in exactly the two other than the $i$-th. Take a pair with the least profile. Then a
point $u$ that shares exactly 3 blocks with $x$ (or $y$), and has a strictly smaller profile with it, must have degree at least 8.

`search.cpp` generates the possible sides of $x$ for each profile, joins every unordered pair of sides, discards joins that
break the degree or capacity conditions, and searches for the last four blocks.

## Results

| profile | side records | joins reached | completion searches | nodes | coverings |
|---|---:|---:|---:|---:|---:|
| 0221 | 160 | 141,460 | 6,045 | 5,481,033 | 0 |
| 0311 | 127 | 69,240 | 3,574 | 3,554,468 | 0 |
| 0320 | 34 | 6,394 | 612 | 1,465,111 | 0 |
| 0410 | 29 | 7,478 | 494 | 860,449 | 0 |
| 0500 | 0 | 0 | 0 | 0 | 0 |
| 1111 | 951 | 16,713,903 | 2,481,939 | 1,655,514,331 | 0 |
| 1210 | 531 | 7,097,033 | 660,902 | 212,120,430 | 0 |
| 1300 | 277 | 2,813,575 | 86,311 | 9,476,959 | 0 |
| 2100 | 1,715 | 218,525,561 | 112,698 | 15,411,791 | 0 |

Side records and completion searches equal the note's in every profile. The joins reached are fewer than the note's in 1210
(7,097,159) and 2100 (222,704,338), because this program discards some joins earlier.

The second program described in the issue compares $q$ alone. `count.cpp` with `QONLY` set applies that rule and counts the
searches without running them. It gives 2,481,939 for 1111 and 1,131,454 for 1210, the figures reported for that program. The searches
themselves were not run under the weaker rule.

## Files

| file | content |
|---|---|
| `search.cpp` | the search, with one log line per side record |
| `count.cpp` | the same program, for counting: `COUNTONLY` skips the searches, `QONLY` compares $q$ alone |
| `logs/` | the logs, one line per side record; `<profile>_<worker>of<workers>.log` |
| `check_logs.py` | checks that every record is present once, adds up the logs and compares with the note's counts |

## Reproduce

```sh
c++ -O3 -std=c++17 -o search search.cpp && c++ -O3 -std=c++17 -o count count.cpp
python3 check_logs.py                                     # totals of the stored logs
mkdir -p out && WK=0 WN=1 LOGDIR=out ./search 9 run 0311  # one profile; WK of WN workers; needs all three variables
COUNTONLY=1 QONLY=1 ./count 9 run 1210                    # under a minute
```

The full search took about 4.2 CPU hours on macOS arm64; profile 1111 is most of it. `search` pauses between records while the
load average is 8 or more, and on a restart it skips records already in the log.

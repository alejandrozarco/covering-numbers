# Covering numbers $C(17,8,3)$, $C(20,10,3)$, $C(22,11,3)$ and the family $C(2m,m,3)$: computation and certificates

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.23063929.svg)](https://doi.org/10.5281/zenodo.23063929)

Status: **computational certificates, not peer reviewed.** First published 2026-09-29; $C(22,11,3)$, `family/` and
`upper/` added 2026-09-30; `m9/` added 2026-11-01. **Produced by AI models** under the direction of the repository owner; see
[`AI_DISCLOSURE.md`](AI_DISCLOSURE.md).

> [!IMPORTANT]
> This repository is a public, timestamped, AI-produced **warrant** for $C(17,8,3) = 18$, $C(20,10,3) = 15$ and
> $C(22,11,3) = 15$ (bounds listed in the La Jolla Covering Repository, Zenodo record 19735294), for the statement on
> the family $C(2m,m,3)$ in `family/`, for the computation on $C(18,9,3)$ in `m9/` (whose proofs were not kept, so its
> evidence is weaker; see `m9/README.md`), and for the coverings in `upper/`: machine-checked arguments that no human has
> yet digested. We do not regard these questions as settled by it. Independent verification and human-readable
> expositions are welcome, and credit for a human-readable proof belongs to whoever writes one. To refer to the
> computational results, please cite the archived repository
> ([doi:10.5281/zenodo.23063929](https://doi.org/10.5281/zenodo.23063929)). Questions, checks and corrections:
> [GitHub issues](https://github.com/alejandrozarco/covering-numbers/issues).

$C(v,k,t)$ is the minimum number of $k$-subsets (blocks) of a $v$-set such that every $t$-subset lies in some block.
The La Jolla Covering Repository (Zenodo record 19735294, v1.2, 2026-04-24) lists $17 \le C(17,8,3) \le 18$,
$14 \le C(20,10,3) \le 15$ and $14 \le C(22,11,3) \le 15$. The computations here find no covering with 17, 14 resp. 14
blocks, which together with the coverings in `coverings/` indicates $C(17,8,3) = 18$, $C(20,10,3) = 15$ and
$C(22,11,3) = 15$.

For $C(17,8,3)$ see also "The Covering Number C(17,8,3) = 18" by J. Hartley and M. A. Olson, listed on
https://www.jonathanhartley.net/research (seen 2026-09-29; as of 2026-10-06 marked as an SSRN working paper, which
we have not located). We learned of it after this computation was done; the two results were obtained
independently.

## Method (outline)

For $(v,k,b) = (17,8,17)$, $(20,10,14)$ resp. $(22,11,14)$, counting forces every point into exactly $r = 8$, $7$ resp. $7$ blocks,
and the blocks through a point (point removed) form an optimal $`2\text{-}(v-1,k-1,1)`$ covering with $r$ blocks
($C(16,7,2) = 8$, $C(19,9,2) = 7$, $C(21,10,2) = 7$). `scripts/counting.py` checks the arithmetic for the first two;
for the third, $11 \cdot 14 = 22 \cdot 7$ and $C(21,10,2) \ge \lceil 21 \cdot 3/10 \rceil = 7$ (Schönheim).
`proofs/lb/` certifies $C(16,7,2) \ge 8$.
These link coverings are classified up to isomorphism: 185 classes for $(16,7,2)$ with 8 blocks, 2132 classes for
$(19,9,2)$ with 7 blocks, 11241 classes for $(21,10,2)$ with 7 blocks (`data/links_*.json`). The first two
classifications were made with `scripts/enum_links.c` and `scripts/classify_links.py` (nauty via pynauty). The third
was made with nauty's `genbg` (`scripts/genbg_links.py`), which lists the bipartite block–point incidence graphs with
7 blocks of degree 10 and 21 points of degree at least 3 in which every two points have a common block (`-Y1`), each
exactly once up to isomorphism. Degree at least 3 is forced: a point must meet the other 20 points in blocks of 9
further points. `runs/links_21_10/genbg_run.log` records the command (10 s) and reproduces `data/links_21_10.json`
byte for byte. As a cross-check, the `enum_links.c` pipeline rebuilds the same 11241 classes, matched one to one with
nauty certificates (`runs/links_21_10/enum_links_crosscheck.log`), and an independent classifier written for the
audit agrees as well.
For each class, `scripts/gen_ext.py` writes a CNF for the remaining blocks with the link of a root point fixed.
Root choice: let $M$ be the maximum pair degree $\lambda(pq)$ of a hypothetical covering and
$`\mu(p) = \#\{q : \lambda(pq) = M\}`$; take as root a point maximising $\mu$. Since $\lambda(pq)$ is the degree of
$q$ in the link of $p$, the root's link $L$ has maximum degree $M$ and $\mu(\text{root})$ points of that degree, so
every pair satisfies $`\lambda \le M_L`$ and every point has at most $`\mu_L`$ partners at degree $`M_L`$; these
constraints are added. Symmetry breaking: lex-leader constraints for $`\mathrm{Aut}(L) \times S_{b-r}`$ acting on the
incidence matrix of the new blocks (all other constraints are invariant, so each orbit keeps its lex-greatest
member); see the header of `gen_ext.py`. Every CNF is solved by CaDiCaL with a DRAT proof, which is checked by
drat-trim and, after conversion to LRAT, by cake_lpr.

## The family $C(2m,m,3)$ (`family/`, added 2026-09-30)

For $m \ge 4$ the Schönheim bound gives $C(2m,m,3) \ge 14$. `family/FAMILY.md` contains an argument (AI-produced, not peer reviewed) that
$C(2m,m,3) = 14$ iff $4 \mid m$, and that $C(2m,m,3) = 15$ for $m \ge 6$ with $4 \nmid m$, $m \ne 9$. The upper
bounds are blow-ups of $\mathrm{AG}(3,2)$ and $\mathrm{PG}(3,2)$ (explicit coverings in `family/coverings/`). The lower bound
reduces, by a written argument (`FAMILY.md` §1–§4), to a finite "Key Lemma" about $\tfrac12$-balanced 3-wise
intersecting families of 7-subsets of a 14-set. The Key Lemma is checked by computer: 41 certificates
(`family/kl_certs/`), each consisting of exact Farkas certificates for linear-arithmetic lemmas and a CNF refuted
with a DRAT proof. `family/verify_kl.sh` re-checks everything from scratch (about 80 CPU minutes; tools via
`$SAT_TOOLS` as above; `--full` also re-checks the direct $m = 9$ proof). Reviews of the argument and of the
certificates are in `family/audit/`. The cases $m = 10, 11$ are also covered by the independent computations above.
For $m = 9$ this argument gives only $15 \le C(18,9,3) \le 16$.

## The case $C(18,9,3)$ (`m9/`, added 2026-11-01)

The La Jolla Covering Repository lists $14 \le C(18,9,3) \le 16$. `m9/` describes a computation that finds no covering
with 15 blocks: a written reduction to 1380 CNF formulas, each recorded as unsatisfiable. Together with a 16-block covering
this indicates $C(18,9,3) = 16$. **The evidence is weaker than for the results above.** The proofs were checked and then
deleted, so `m9/runs/` holds records of those checks rather than certificates a reader can check; 18 of the cases have no
proof hashes; and only AI systems have reviewed the work. `m9/README.md` sets out what was checked and what was not.

## New upper bounds (`upper/`, added 2026-09-30)

Coverings found by weighted blow-ups of finite geometries, each smaller than the best listed on coveringrepository.com:
$C(45,23,5) \le 63$ (was 65) and $C(44,24,6) \le 126$ (was 128), added 2026-09-30; $C(54,19,4) \le 121$ (128),
$C(55,19,4) \le 121$ (131), $C(65,23,4) \le 121$ (128), $C(69,24,4) \le 121$ (125), $C(64,14,3) \le 156$ (162),
$C(76,16,3) \le 156$ (167) and $C(95,20,3) \le 155$ (160), added 2026-10-07. See `upper/README.md`.

## Archive

Release v7 is archived at Zenodo: [doi:10.5281/zenodo.25603546](https://doi.org/10.5281/zenodo.25603546)
(all versions: [doi:10.5281/zenodo.23063929](https://doi.org/10.5281/zenodo.23063929)). v7 (2026-12-24) adds
`m9/issue1_rerun/`, a re-run of the case split from issue 1, without proof certificates. v6 (2026-11-23),
[doi:10.5281/zenodo.24468324](https://doi.org/10.5281/zenodo.24468324), adds a note on
other results for the `upper/` cells; `family/` and `m9/` are there as in v5,
[doi:10.5281/zenodo.24020150](https://doi.org/10.5281/zenodo.24020150), the version cited by the paper. v5 (2026-11-06) adds the finished
re-runs of cases 1175 and 1376 and the link-list completeness certificate to `m9/`, which first appears in release v4
(2026-11-01), [doi:10.5281/zenodo.23860911](https://doi.org/10.5281/zenodo.23860911). Earlier release: v3,
[doi:10.5281/zenodo.23218565](https://doi.org/10.5281/zenodo.23218565).

## Figures

Regenerate with `python3 figures/make_figures.py` (matplotlib).

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="figures/coverings_dark.svg">
  <img alt="Incidence matrices of the 18-block (17,8,3) covering and the 15-block (20,10,3) and (22,11,3) coverings" src="figures/coverings_light.svg">
</picture>

Incidence matrices of the coverings in `coverings/` (rows: blocks, columns: points).

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="figures/links_dark.svg">
  <img alt="Number of link classes per point-degree sequence: 185 classes for (17,8,3), 2132 for (20,10,3), 11241 for (22,11,3)" src="figures/links_light.svg">
</picture>

Link classes (optimal $(16,7,2)$ coverings with 8 blocks; optimal $(19,9,2)$ and $(21,10,2)$ coverings with 7 blocks),
grouped by the
degree sequence of their points. One CNF per class.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="figures/instances_dark.svg">
  <img alt="Distributions of CaDiCaL solve time and DRAT proof size per formula, for all three cases" src="figures/instances_light.svg">
</picture>

Per-formula CaDiCaL solve time and DRAT proof size, from `runs/*/results.jsonl`.

## Contents

| path | content |
|---|---|
| `scripts/` | generator and driver (`run_case.py`), covering checker (`check_covering.py`), link classifiers (`enum_links.c` + `classify_links.py`; `genbg_links.py`) |
| `data/links_16_7.json`, `data/links_19_9.json`, `data/links_21_10.json` | link classifications (class representatives + automorphism generators) |
| `runs/*/results.jsonl` | one row per class: CNF sha256, solver status, proof sha256, checker verdicts |
| `runs/links_21_10/` | genbg run record and the enum_links cross-check for the $(21,10,2)$ classification |
| `proofs/C17_8_3_b17/`, `proofs/C20_10_3_b14/`, `proofs/C22_11_3_b14/` | DRAT proofs (xz), one per class |
| `proofs/lb/`, `runs/lb_c16_7_2_*.log` | certificate for $C(16,7,2) \ge 8$ |
| `coverings/C17_8_3_b18.txt` | an 18-block $(17,8,3)$ covering |
| `coverings/C20_10_3_b15.txt` | the 15-block $(20,10,3)$ covering listed in the La Jolla Covering Repository |
| `coverings/C22_11_3_b15.txt` | a 15-block $(22,11,3)$ covering |
| `figures/` | figures and the script that makes them |
| `family/` | the $C(2m,m,3)$ argument, Key Lemma certificates, verifier, coverings, reviews |
| `m9/` | the $C(18,9,3)$ computation: generator, case list, run records (no proofs), controls, reviews |
| `upper/` | new coverings from weighted blow-ups (9 parameter sets), scans, builder, review |
| `LICENSE` | Apache License 2.0 |
| `MANIFEST.sha256` | sha256 of every file |

## Licence

Apache License 2.0 (`LICENSE`) for the whole repository: code, certificates, data and text. Not covered:
`coverings/C20_10_3_b15.txt` is the covering listed in the La Jolla Covering Repository (D. M. Gordon), included for
reference under that repository's terms. The tools named under Reproduce (CaDiCaL, drat-trim, cake_lpr, nauty/pynauty)
are not included and keep their own licences.

## Reproduce

Requirements: Python 3 with `pynauty`; a C compiler; builds of CaDiCaL, drat-trim and cake_lpr in one directory
`$SAT_TOOLS` (`cadical/build/cadical`, `drat-trim/drat-trim`, `cake_lpr/cake_lpr`). Versions used:
CaDiCaL 3.0.1 (c607304), drat-trim 2e3b2dc, cake_lpr a36874a, pynauty 2.8.8.1, macOS arm64.

```sh
cc -O2 -o scripts/enum_links scripts/enum_links.c
python3 scripts/check_covering.py 17 8 3 coverings/C17_8_3_b18.txt
python3 scripts/check_covering.py 20 10 3 coverings/C20_10_3_b15.txt
python3 scripts/check_covering.py 22 11 3 coverings/C22_11_3_b15.txt
# re-run a case from scratch (regenerates every CNF; compare cnf_sha256 with runs/*/results.jsonl):
mv runs/C17_8_3_b17 runs/C17_8_3_b17.published
SAT_TOOLS=/path/to/tools python3 scripts/run_case.py 17 8 17 8 --proof     # 185 classes, ~1 min
SAT_TOOLS=/path/to/tools python3 scripts/run_case.py 20 10 14 7 --proof    # 2132 classes, ~10 min
SAT_TOOLS=/path/to/tools python3 scripts/run_case.py 22 11 14 7 --proof    # 11241 classes, ~45 min
# to also redo the link classification, delete data/links_16_7.json / data/links_19_9.json / data/links_21_10.json first
# (21,10,2) with genbg (nauty 2.9.3), as recorded in runs/links_21_10/genbg_run.log:
genbg -q -Y1 -d10:3 -D10:7 7 21 70:70 > links_21_10.g6 && python3 scripts/genbg_links.py 21 10 7 2 3 data/links_21_10.json --from links_21_10.g6
```

To check a stored proof directly: `xz -dk proofs/C17_8_3_b17/e0.drat.xz`, regenerate the CNF for class 0 with
`scripts/gen_ext.py` (see `run_case.py` for the exact arguments), then `drat-trim e0.cnf e0.drat`.

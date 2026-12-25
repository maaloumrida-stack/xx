*This project has been created as part of the 42 curriculum by rmaaloum, oanajbou.*

# push_swap

## Description

`push_swap` sorts a list of unique integers using two stacks (`a`, `b`) and the
eleven Push_swap operations (`sa sb ss pa pb ra rb rr rra rrb rrr`). It prints
the operation stream on `stdout`, one operation per line. The goal is to use as
few operations as possible; every complexity class below is measured **in
generated Push_swap operations**, not in classical array steps.

Four strategies are embedded in the binary:

| Flag         | Method                                               | Class (in ops) |
|--------------|------------------------------------------------------|----------------|
| `--simple`   | Selection sort (minimum extraction)                  | O(n^2)         |
| `--medium`   | Bucket / chunk sort over ranks                       | O(n*sqrt(n))   |
| `--complex`  | Binary LSD radix sort over ranks                     | O(n log n)     |
| `--adaptive` | One of the three, chosen from the disorder (default) | see below      |

Already sorted input is detected once before sorting, whatever the flag, and
produces no operation. `--bench` prints the disorder, the strategy and its
class, the total and per-operation counts on `stderr`; `stdout` keeps the
operation stream only.

## Instructions

```sh
make            # builds ./push_swap
make bonus      # builds ./checker (bonus)
make clean / fclean / re

./push_swap 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --bench --complex 4 67 3 87 23 2> bench.txt
./push_swap --bench --adaptive 4 67 3 87 23 2> bench.txt | ./checker 4 67 3 87 23
```

* The first integer is the top of stack `a`; the input order is preserved.
* Flags may appear anywhere in the arguments. Only one strategy is selected;
  `--adaptive` (the default) is used when no strategy flag is given.
* Errors (non-integer, empty argument, value outside `int` range, duplicate,
  unknown flag) print `Error` on `stderr` and exit with status 1.
* With no numbers the program prints nothing. If `a` is already sorted it
  prints no operation regardless of the flag.
* `--bench` output goes to `stderr` only; it never mixes with the operation
  stream on `stdout`.

## Implementation overview

* **Stacks** - contiguous arrays (`t_stack`: `data`, `size`), index 0 is the
  top. Operations shift elements in C; only emitted operations are graded.
* **Context** - one `t_ps` value carries both stacks, the per-operation counts,
  the forced mode, the chosen tier, the strategy/complexity labels, the
  `--bench` flag and the measured disorder. There is no global variable.
* **Operations** - each operation mutates `ps->a` / `ps->b` and calls
  `put_op(ps, op)`, the single choke point that prints the operation name and
  increments `ps->cnt[op]`. The benchmark totals are summed at print time.
* **Parsing** - a hand-written integer parser (sign, digits, `int` range,
  duplicates) and a flag filter; no libc conversion is used.
* **Ranks** - after validation, every value is replaced once by its rank
  (`0..n-1`) before any operation (plain C, zero Push_swap operations). Every
  strategy works on this permutation; the complexity claims are unaffected.
* **Disorder** - `inversions / total pairs`, computed before any move, exactly
  as specified in the subject.

## Algorithms: explanation and justification

### Sorted input

If `a` is already ascending, no operation is emitted; the check happens once
before sorting, for every strategy.

### Simple - selection sort, O(n^2)

Rotate the smallest remaining value to the top of `a` (`ra` / `rra`, shortest
way) and `pb` it, until `a` has three elements or is already sorted. Sort the
last three directly (`sort_three`, at most two operations), then `pa` the rest
back (the largest of the extracted values is on top of `b`, which rebuilds
ascending order).

*Bound:* at most n/2 rotations + 1 `pb` per extraction, at most n extractions,
plus n `pa` -> **O(n^2)** operations. *Space:* O(n).

### Medium - bucket sort over ranks, O(n * sqrt(n))

`k = ceil(sqrt(n))` buckets of size `w = ceil(n/k)`; the stack already contains
the ranks, so the bucket of an element is simply `rank / w`.

* **Phase 1** - for each bucket `j`, sweep the whole of `a`: if the top belongs
  to bucket `j` do `pb`, otherwise `ra`.
* **Phase 2** - from the highest bucket down: find that bucket's maximum in
  `b`, rotate it to the top with the shorter of `rb` / `rrb`, then `pa`.

*Bound:* at most `k` sweeps of at most `n` rotations -> O(n*sqrt(n)); phase 2 costs at
most `w` rotations per element -> O(n*sqrt(n)); pushes are O(n). *Space:* O(n)
metadata.

### Complex - LSD radix sort over ranks, O(n log n)

`bits = ceil(log_{2} n)`. One pass per bit, least significant first: inspect the
top of `a` `n` times - bit 0 -> `pb`, bit 1 -> `ra` - then `pa` everything back.
The partition is stable, so after the last bit `a` is sorted. The pass loop
stops early if `a` is already sorted.

*Bound:* `ceil(log_2 n)` passes x at most `2n` operations = **O(n log n)**,
independent of the input order. *Space:* O(n) metadata.

### Adaptive - chosen from the disorder

| Disorder `d`     | Method         | Class        |
|------------------|----------------|--------------|
| `d < 0.2`        | selection sort | O(n^2)       |
| `0.2 <= d < 0.5` | bucket sort    | O(n*sqrt(n)) |
| `d >= 0.5`       | radix sort     | O(n log n)   |

The thresholds 0.2 / 0.5 are fixed by the subject. A random permutation has an
expected disorder of 0.5 (each pair is inverted with probability 1/2), so below
0.2 the input is mostly ordered and the quadratic bound is rarely reached; the
middle band is locally disordered, where the bucket strategy exploits locality;
from 0.5 on only the input-independent O(n log n) bound is safe. Each tier
checks for an already sorted stack first. For inputs of five elements or fewer
the adaptive path (and the forced medium/complex strategies) use the simple
sorter, since all complexity classes are constant at that size. The selector
costs O(n^2) CPU (pair counting) and **zero** operations.

## Benchmarks (measured on this machine, 5 random permutations per cell)

| n   | simple                 | medium      | complex | adaptive    |
|-----|------------------------|-------------|---------|-------------|
| 100 | 1317 - 1595 (avg 1474) | 840 - 880   | 1084    | 848 - 1084  |
| 500 | ~ 32 700               | 8360 - 8477 | 6784    | 6784 - 8599 |

Relative to the subject's targets:

* n = 100 - default `--adaptive`: always under 1500 (**good**); minimum
  requirement (< 2000) always met.
* n = 500 - default `--adaptive`: always under 12 000 (**pass**); under 8000
  (**good**) only when the high-disorder tier (radix, 6784) is selected; the
  medium tier lands around 8400. No strategy reaches the "excellent" targets
  (700 / 5500).

The complex count is value-independent: radix always emits the same number of
operations for a given `n` (the rank permutation is `0..n-1`). Re-measure with
the evaluation checker before the defense.

## Bonus: checker

`make bonus` builds `./checker`: it takes the stack as arguments, reads one
operation per line on `stdin`, executes them without printing, then prints
`OK` if `a` is sorted ascending and `b` is empty, `KO` otherwise. Invalid
arguments or unknown operations print `Error` on `stderr`.

## Contributions

| Learner  | Contribution                                                                                                                                                                                                                                                                                             |
|----------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| rmaaloum | simple selection strategy, complex binary radix strategy, benchmark report design, checker. (ops, parser and medium strategy were done too, but a decision to substitute them with partner's versions was eventually made.)                                                                              |
| oanajbou | parsing and validation, operations layer, `t_ps` context and per-operation counters, fast paths, medium bucket strategy, adaptive selector, randomized verification, README. (complex strategy using merge sort was also done, but a decision to adopt partner's complex strategy using radix was made.) |

Both learners reviewed the whole code, run the tests and can explain and defend
any part of it during the evaluation.

## Resources

* Donald Knuth, *The Art of Computer Programming, Vol. 3: Sorting and Searching*.
* Steven S. Skiena, *The Algorithm Design Manual*.
* Wikipedia: *Big O notation*, *Analysis of algorithms*, *Radix sort*.
* The Push_swap subject (v1.2) and the 42 Norm.

**Use of AI.** Browser-Based Web LLM Interfaces (DeepSeek, ChatGPT, Claude) were
used on many occasions to deepen understanding and broaden the exploration in the
research phase (e.g. mathematics of permutations) as well as certain aspects of
the implementation phase (discussing algorithm designs like bucket partitioning,
merge sort over two stacks, radix, reviewing understanding, auditing and reviewing
the code), profiting from LLMs' semantics-aware abilities and the almost unlimited
possibilities they brings. Every AI-proposed change was read, had its underlying
architecture/design details analyzed and sometimes simplified, traced on small
examples multiple times and validated with the tests and the checker before being kept;
both learners can explain and defend all of the submitted code.
At the very end a final read-only audit pass (no correcting/editing, only scan and report)
was done using Claude Code Harness, to make sure no mistake accidentally slipped by,
and that all details in the subject PDF specs were satisfied.

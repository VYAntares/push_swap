# push_swap

A sorting algorithm built on two stacks and a deliberately crippled instruction set —
and a checker that verifies the instructions it produces.

---

## About

`push_swap` is an algorithm project from the [42 School](https://42.fr) core curriculum.
You are given a random permutation of integers on a stack `a`, an empty stack `b`, and
eleven operations. You may not compare-and-swap freely, you may not use an auxiliary
array, and you may not print anything except the operations themselves.

The goal is to output the **shortest possible sequence of operations** that leaves `a`
sorted in ascending order and `b` empty. The grade is a direct function of how many
operations you emit, so the project is really an exercise in finding a better algorithm
rather than in writing more code.

The bonus program, `checker`, reads a sequence of operations from standard input, applies
them to the initial stack, and reports whether the result is actually sorted.

Written in C99 under `-Wall -Wextra -Werror`, conforming to the **Norm**, 42's coding
standard.

---

## The instruction set

| Operation | Effect |
|---|---|
| `sa` | Swap the first two elements of `a` |
| `sb` | Swap the first two elements of `b` |
| `ss` | `sa` and `sb` at the same time |
| `pa` | Push the top of `b` onto `a` |
| `pb` | Push the top of `a` onto `b` |
| `ra` | Rotate `a` up — the first element becomes the last |
| `rb` | Rotate `b` up |
| `rr` | `ra` and `rb` at the same time |
| `rra` | Reverse-rotate `a` — the last element becomes the first |
| `rrb` | Reverse-rotate `b` |
| `rrr` | `rra` and `rrb` at the same time |

---

## Build

```bash
make          # builds push_swap
make bonus    # builds checker
make clean    # removes object files
make fclean   # removes object files and both binaries
make re       # fclean + make
```

Requires `cc` and `make`. No other dependencies.

---

## Usage

### push_swap

Pass the integers as separate arguments:

```bash
./push_swap 4 67 3 87 23
```

It prints one operation per line:

```
pb
ra
pb
sa
pa
pa
```

Count them by piping into `wc`:

```bash
ARG=$(shuf -i 1-10000 -n 100); ./push_swap $(echo $ARG) | wc -l
```

### checker (bonus)

`checker` takes the same arguments and reads operations on standard input. It prints `OK`
if the resulting stack is sorted, `KO` otherwise, and `Error` on an invalid instruction:

```bash
./push_swap 4 67 3 87 23 | ./checker 4 67 3 87 23
# OK
```

### Errors

The program writes `Error` followed by a newline to **stderr** and exits when the input
contains anything that isn't a valid list of integers:

- a non-numeric argument
- a value outside the range of an `int`
- a duplicate value

With no arguments at all, it exits silently without printing anything.

---

## Performance

The benchmark 42 grades against, and what this implementation achieves:

| Stack size | Requirement for full marks | Measured |
|---|---|---|
| 3 | ≤ 3 operations | ≤ 2 (all six permutations) |
| 5 | ≤ 12 operations | ≤ 10 (worst of 30 random runs) |
| 100 | < 700 operations | avg ≈ 604, worst 631 (5 runs) |
| 500 | < 5500 operations | avg ≈ 5407, range 5249 – 5696 (15 runs) |

Both graded sizes land inside the top bracket: 100 elements finish comfortably under the
700-operation threshold, and 500 elements average well under 5500. Figures above are from
repeated runs on random permutations, not best cases.

---

## How it works

Small stacks are special-cased; everything else uses a **cost-based greedy** strategy,
often called the *Turk algorithm*.

**1. Small cases.** Two elements need at most one `sa`. Three elements are one of six
permutations, each handled by a hardcoded two-or-three-operation sequence.

**2. Seed `b`.** Push all but three elements onto `b`, keeping the three smallest values
behind so the remaining `a` can be sorted trivially.

**3. Cost analysis.** For every node in `b`, compute:
- its **target** in `a` — the smallest value larger than it, wrapping to the minimum of
  `a` when the node is larger than everything;
- the number of rotations to bring it to the top of `b`;
- the number of rotations to bring its target to the top of `a`;
- combining the two into a single **price**, discounted when both stacks rotate in the
  same direction and `rr` / `rrr` can do two moves for the price of one.

**4. Move the cheapest.** Rotate both stacks toward the cheapest node — using the combined
`rr` / `rrr` operations wherever the directions agree — then `pa` it into place.

**5. Repeat, then finish.** Recompute the costs and repeat until `b` is empty, then rotate
`a` so its minimum sits on top.

The cost model is what makes this fast: because it accounts for the combined rotations
before choosing, it consistently beats the naive "push everything, pull the smallest
back" approaches by a wide margin.

---

## Project structure

```
push_swap/
├── main.c                       # entry point, algorithm selection
├── checker.c                    # bonus: instruction verifier
├── push_swap.h
├── stack_init.c                 # argument parsing and validation
├── stack_utils.c                # stack introspection helpers
├── error_free.c                 # error reporting and cleanup
├── push_command.c               # pa, pb
├── swap_command.c               # sa, sb, ss
├── rotate_command.c             # ra, rb, rr
├── rev_rotate_command.c         # rra, rrb, rrr
├── tiny_sort.c                  # hardcoded sorts for 2 and 3 elements
├── big_destroyer_init.c         # target / price / cheapest computation
├── big_destroyer_command.c      # the cost-driven main loop
├── get_next_line.c              # used by checker to read instructions
├── get_next_line_utils.c
├── get_next_line.h
└── Makefile
```

The stacks are doubly linked lists of `t_stack_node`, each node carrying its value plus
the bookkeeping the cost model needs: current index, target node, price, and whether it
is currently the cheapest to move.

---

## A note on the commit history

This project was originally developed and submitted on **Vogsphere**, the self-hosted
Git server 42 uses internally for project submission and peer evaluation. Vogsphere
repositories are provisioned per student, per project, and live on the school's
infrastructure rather than on a public forge — so what you see here is the final graded
snapshot imported into GitHub, not the day-to-day commit history. The code is exactly
what was submitted and defended during evaluation.

---

## License

Educational project, released as-is for reference.

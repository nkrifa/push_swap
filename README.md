*This activity has been created as part of the 42 curriculum by colauren, nkrifa.*

# push_swap

> Because Swap_push isn't as natural.

## Description

`push_swap` is a sorting program with a twist: the numbers live on a **stack**, and the only way to move them is a small set of operations on two stacks, `a` and `b`. The program receives a list of integers, and prints on the standard output the **shortest list of operations** it can find that sorts them in ascending order in stack `a`, the smallest number on top.

The goal of the project is to discover **algorithmic complexity** in a concrete way. Every strategy is measured in **number of operations printed**, not in CPU time, and the same input can cost a few hundred or tens of thousands of operations depending on the algorithm chosen.

### The operations

| Operation | Effect |
|---|---|
| `sa` / `sb` | Swap the first two elements of `a` / `b` |
| `ss` | `sa` and `sb` at the same time |
| `pa` / `pb` | Take the top of `b` and put it on top of `a` / the top of `a` on top of `b` |
| `ra` / `rb` | Rotate `a` / `b` up: the first element becomes the last |
| `rr` | `ra` and `rb` at the same time |
| `rra` / `rrb` | Rotate `a` / `b` down: the last element becomes the first |
| `rrr` | `rra` and `rrb` at the same time |

### Features

- Four strategies built into the same binary, selectable at runtime:
  - **simple**, in O(n²);
  - **medium**, in O(n√n);
  - **complex**, in O(n log n);
  - **adaptive**, the default.
- Dedicated sorts for very small inputs: 3 numbers in at most 2 operations, 4 or 5 numbers in at most 12.
- An already sorted input prints nothing (0 operations).
- Arguments can be given separately (`3 2 1`) or grouped in quoted strings (`"3 2 1"`).
- Full error handling: `Error` followed by a newline on the standard error for any non-integer argument, any integer outside the `int` range, any duplicate or any unknown option.

## Instructions

### Compilation

The program is compiled with `cc` and the flags `-Wall -Wextra -Werror`. The `Makefile` first builds the libraries it depends on (`libft` and `Printf`), then the program.

```sh
cd Pushswap
make          # builds the libraries, then ./push_swap
make clean    # removes the object files
make fclean   # removes the object files, the libraries and ./push_swap
make re       # fclean + all
```

### Usage

```sh
./push_swap [--bench] [--simple | --medium | --complex | --adaptive] <numbers...>
```

- The first number is the **top** of stack `a`.
- If no strategy is given, `--adaptive` is used.
- If `--bench` is used, it must come first, before the strategy.
- Without any argument, the program prints nothing and gives the prompt back.

### Examples

```sh
$> ./push_swap 2 1 3
sa
$> ./push_swap --simple 5 4 3 2 1 | wc -l
8
$> ./push_swap --medium 3 2 5 1 4 | wc -l
10
$> ./push_swap 1 2 3 4 5 | wc -l
0
$> ./push_swap 1 2 two
Error
$> ./push_swap 3 2 3
Error
$> ./push_swap 2147483648
Error
```

### Checking the result

The operations can be piped into the `checker` program provided by 42, which prints `OK` if they sort the stack:

```sh
$> ARG="4 67 3 87 23"; ./push_swap --complex $ARG | ./checker_Mac $ARG
OK
```

On macOS, `shuf` is not installed by default. This command generates 500 random distinct numbers and counts the operations:

```sh
$> ARG=$(seq -10000 10000 | sort -R | head -n 500 | tr '\n' ' ')
$> ./push_swap $ARG | wc -l
```

## Algorithms

### Common tool: indexing

Before sorting, every value is replaced by its **rank** (`index_pile`): the smallest value gets index `0`, the largest gets `n - 1`. The algorithms then work on indexes, which are small, consecutive and never negative:

```
values  : 42  -7  1000   3
indexes :  2   0     3   1
```

This makes the medium and complex algorithms much simpler. A "chunk" is just a range of indexes, the maximum of stack `b` is always `size(b) - 1`, and the radix sort only needs to look at the bits of numbers between `0` and `n - 1`.

### Small inputs (2 to 5 numbers)

`run_sort` handles small inputs before calling any strategy, so all strategies benefit from it:

- **3 numbers or fewer** (`ft_sort_three`): the largest number is sent to the bottom with `ra` or `rra`, then the two numbers on top are swapped with `sa` if needed. Each of the 6 possible orders is sorted in **at most 2 operations**.
- **4 or 5 numbers** (`ft_sort_five`): the one or two smallest numbers are pushed to `b`, the 3 remaining are sorted with `ft_sort_three`, then pushed back with `pa`. This takes **at most 12 operations** (10 in all our tests).

`run_sort` also checks first whether the input is already sorted, and prints nothing in that case.

### Simple: selection by minimum extraction, O(n²)

`sort_simple` is a **selection sort** adapted to stacks:

1. Find the smallest number of `a` and bring it to the top by the shortest way (`bring_to_top`). If it is in the upper half, use `ra`, otherwise use `rra`.
2. Push it to `b` with `pb`.
3. Repeat until 5 numbers are left in `a` (sorted with `ft_sort_five`), or until `a` is already sorted.
4. Push everything back with `pa`. Each minimum was pushed on top of the previous one, so `b` is sorted and comes back in the right order.

**Complexity.** Bringing the minimum of a stack of size `k` to the top costs at most `k / 2` rotations. Summed over the whole stack, this gives about `n² / 4` rotations, plus `n` pushes each way: **O(n²) operations**. The only memory used is the two linked lists: **O(n) space**.

This algorithm is the best one for **small inputs** (up to about 15 numbers): it has no setup cost and never makes a useless move.

### Medium: chunks with a sliding window, O(n√n)

`sort_medium` works in two steps.

**Step 1: `push_chunks` moves `a` to `b` in rough order.** A counter `pushed` counts the numbers already moved to `b`, and a window of width `chunk = 1.5 × √n` decides which numbers may go. For the number on top of `a`:

| Its index | Action | Why |
|---|---|---|
| `≤ pushed` | `pb`, then `rb` | It is small: it goes to the **bottom** of `b` |
| `≤ pushed + chunk` | `pb` | It is allowed in: it stays on **top** of `b` |
| larger | `ra` | Too large for now: it will come back later |

Each `pb` increases `pushed`, so the window slides up step by step. At the end, `b` is sorted "by bands": the large numbers are near the top, the small ones near the bottom.

**Step 2: `push_back_max` moves `b` back to `a`, largest first.** The maximum of `b` is always the index `size(b) - 1`. It is brought to the top of `b` by the shortest way (`rb` or `rrb`), then pushed with `pa`. Each number lands on top of a larger one, so `a` ends up sorted.

**Example** with indexes `4 0 5 2 1 3` and `chunk = 3` (top of the stack on the left):

```
                                   a             b             pushed
start                              4 0 5 2 1 3   .               0
4 > 0+3            → ra            0 5 2 1 3 4   .               0
0 ≤ 0              → pb            5 2 1 3 4     0               1
5 > 1+3            → ra            2 1 3 4 5     0               1
2 ≤ 1+3            → pb            1 3 4 5       2 0             2
1 ≤ 2              → pb rb         3 4 5         2 0 1           3
3 ≤ 3              → pb rb         4 5           2 0 1 3         4
4 ≤ 4              → pb rb         5             2 0 1 3 4       5
5 ≤ 5              → pb rb         .             2 0 1 3 4 5     6
then step 2 brings back 5, 4, 3, 2, 1, 0 with rb/rrb + pa  →  a = 0 1 2 3 4 5
```

The `rb` is skipped when `b` holds a single element, because rotating one element changes nothing.

**Complexity.**

- **Step 1:** a number is skipped with `ra` only while it is above the window. The window moves forward by `chunk` positions about every `chunk` pushes, so `a` is traversed about `n / chunk ≈ √n` times. Each traversal costs at most `n` rotations, so step 1 costs **O(n√n)**.
- **Step 2:** `b` is ordered by bands of width about `chunk`, so the maximum is always close to one end of `b`. Bringing it up costs **O(√n)** per number, so step 2 also costs **O(n√n)**.

Space: **O(n)**.

**Why a sliding window.** The classic version uses fixed chunks (`0–19`, then `20–39`, …). The sliding window gives the same O(n√n) bound with simpler code: no chunk boundaries to manage, and the band of allowed numbers grows naturally. The factor `1.5` was chosen by testing several values on 100 and 500 random numbers.

### Complex: LSD radix sort on indexes, O(n log n)

`sort_complex` is a **binary radix sort** (least significant bit first) on the indexes:

1. For each bit, starting from bit 0, go through the whole of `a` once. If the bit of the number is `1`, keep it in `a` with `ra`; if it is `0`, send it to `b` with `pb`.
2. Push everything back from `b` with `pa`.
3. Move to the next bit, until `a` is sorted.

Each pass is a **stable** split on one bit. After the pass on bit `k`, the numbers are sorted by their `k + 1` lowest bits. Because the indexes go from `0` to `n - 1`, `⌈log₂ n⌉` passes are enough.

**Complexity.** Each pass costs at most `n` operations (`ra` or `pb`) plus at most `n` operations (`pa`), so at most `2n × ⌈log₂ n⌉` in total: **O(n log n)**. For 500 numbers, that is 9 passes and always exactly **6784 operations**, whatever the input order. Space: **O(n)**.

The radix sort is simple, its cost is predictable and it has the best asymptotic class. However, it never takes advantage of an input that is already partly sorted. For the sizes tested in this project (up to 500), our medium algorithm prints fewer operations.

### Adaptive (default)

`sort_adaptive` chooses the strategy that prints the fewest operations. In the current version, the choice is based on the **size** of the input:

| Size | Strategy | Reason |
|---|---|---|
| 1 to 5 | `ft_sort_three` / `ft_sort_five` | Handled before by `run_sort` |
| 6 to 15 | `sort_simple` | No setup cost, best on small inputs |
| 16 and more | `sort_medium` | Best from 16 numbers on, and the gap grows quickly |

**Choice of the threshold.** We measured the average number of operations of each strategy on random inputs, with 100 runs per size around the threshold:

| Numbers | simple | medium | complex |
|---|---|---|---|
| 10 | **27** | 34 | 65 |
| 14 | **48** | 50 | 87 |
| 16 | 59 | **58** | 96 |
| 20 | 85 | **77** | 160 |
| 100 | 1469 | **579** | 1084 |
| 500 | 32722 | **5056** | 6784 |

The two curves cross at 16 numbers, hence the threshold of 15.

## Performance

Average and worst number of operations on random inputs. Each result was checked by replaying the operations on both stacks.

| Strategy | 100 numbers (avg / max) | 500 numbers (avg / max) |
|---|---|---|
| simple | 1465 / 1713 | 32367 / 33577 |
| medium | 585 / 607 | 5038 / 5193 |
| complex | 1084 / 1084 | 6784 / 6784 |
| **adaptive** (default) | **587 / 609** | **5061 / 5156** |

The subject asks for less than 700 operations for 100 numbers and less than 5500 for 500 numbers to reach the "excellent" level. The default strategy meets both.

## Data structures

Each stack is a **singly linked list**:

```c
typedef struct s_pile
{
	int				value;
	int				index;
	struct s_pile	*next;
}	t_pile;
```

- `value` is the number given as an argument; `index` is its rank, computed once before sorting.
- `push`, `swap` and `rotate` only change a few pointers at the top of the list: **O(1)**. `reverse rotate` has to walk to the second to last node: **O(n)** in CPU time, but it still counts as a single operation in the push_swap model.
- The operations are written once for any stack (`swap_pile`, `push_pile`, `rotate_pile`, `reverse_rotate_pile`), and receive the text to print (`"ra\n"`, `"rb\n"`…) as a parameter.
- The strategies are stored in an **array of function pointers** indexed by the `t_algo` enum (`SIMPLE`, `MEDIUM`, `COMPLEX`, `ADAPTIVE`), so `run_sort` calls the selected one without a chain of `if`.

## Project structure

| File | Content |
|---|---|
| `main.c` | Entry point: parsing, sorting, freeing |
| `parsing_options.c` | Reads `--bench` and the strategy selector |
| `parsing_numbers.c` | Checks each number, converts it, detects duplicates |
| `parsing_join.c` | Joins all arguments into one string before splitting it |
| `errors.c` | Prints `Error` on the standard error, frees memory and exits |
| `pile_utils.c` | Creates, appends, measures and frees a stack |
| `operations_0.c` | `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr` |
| `operations_1.c` | `sa`, `sb`, `ss`, `pa`, `pb` |
| `sort.c` | `run_sort` (dispatcher), indexing, `is_sorted`, complex and adaptive strategies |
| `sort_utils.c` | `bring_to_top`, position search, sorts for 3 and 5 numbers |
| `sort_simple.c` | Simple strategy |
| `sort_medium.c` | Medium strategy |
| `push.h` | Structures, enum and prototypes |

## Contributions

| | colauren | nkrifa |
|---|---|---|
| Project setup | | `Makefile`, header, integration of `libft`, `Printf` and `get_next_line` |
| Parsing and errors | | Options, numbers, range checks, duplicates, error handling |
| Operations | First version of all the operations | Generic versions (`*_pile`), split into two files |
| Indexing | `index` field and `index_pile` | |
| Strategies | Complex (radix sort), dispatch with function pointers | Simple, medium (chunks), small inputs, adaptive |
| Benchmark | Operation counters and disorder metric (in progress) | Performance measurements |
| Documentation | | `README.md` |

Both of us reviewed and tested the whole project, and can explain any part of it.

## Resources

### References

- The push_swap subject provided by 42.
- [Sorting algorithm — Wikipedia](https://en.wikipedia.org/wiki/Sorting_algorithm): overview and complexity of the classic sorting algorithms.
- [Radix sort — Wikipedia](https://en.wikipedia.org/wiki/Radix_sort): LSD radix sort and why it needs a stable split.
- [Selection sort — Wikipedia](https://en.wikipedia.org/wiki/Selection_sort).
- [Big O notation — Wikipedia](https://en.wikipedia.org/wiki/Big_O_notation).
- [Inversion (discrete mathematics) — Wikipedia](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the pair counting behind the disorder metric.
- Cormen, Leiserson, Rivest, Stein, *Introduction to Algorithms*, chapters 2 (insertion sort, analysis), 8.3 (radix sort) and 10.2 (linked lists).
- `man 3 malloc`, `man 3 free`, `man 2 write`, `man 3 exit`.

### Use of AI

Claude (Anthropic) was used for the following tasks:

- **Documentation**: drafting this `README.md` from our source code.

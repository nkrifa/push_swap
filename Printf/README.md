*This activity has been created as part of the 42 curriculum by colauren.*

# ft_printf

> Because `ft_putnbr()` and `ft_putstr()` aren't enough.

## Description

`ft_printf` is a re-implementation of the C standard library function `printf()`. The goal of the project is to discover **variadic functions** in C (`va_list`, `va_start`, `va_arg`, `va_end`) and to structure a program so that it stays readable and easy to extend.

The project builds a static library, `libftprintf.a`, which exposes a single public function:

```c
int	ft_printf(const char *format, ...);
```

Like the original, `ft_printf` writes to the standard output and returns the **number of characters printed**. It returns `-1` if `format` is `NULL`. Following the subject, the buffer management of the original `printf()` is **not** reimplemented: every character is sent straight to `write(1, ...)`.

### Supported conversions

| Specifier | Prints | Helper |
|-----------|--------|--------|
| `%c` | a single character | `ft_putchar` |
| `%s` | a string (`(null)` if the pointer is `NULL`) | `ft_putstr` |
| `%p` | a `void *` in hexadecimal, prefixed with `0x` (`(nil)` if the pointer is `NULL`) | `ft_puthexp` |
| `%d` / `%i` | a signed decimal integer (base 10) | `ft_putnbr` |
| `%u` | an unsigned decimal integer (base 10) | `ft_putnbru` |
| `%x` | an unsigned integer in lowercase hexadecimal | `ft_puthex` |
| `%X` | an unsigned integer in uppercase hexadecimal | `ft_puthex` |
| `%%` | a percent sign | `ft_putchar` |

Flags, field width and precision are not handled (they are not part of the mandatory part). `%p` with a `NULL` pointer prints `(nil)` to match the behaviour of `printf` with glibc on Linux; macOS prints `0x0` instead.

### Project structure

| File | Role |
|------|------|
| `ft_printf.h` | Header: includes and prototypes |
| `ft_printf.c` | `ft_printf` (main loop) and `ft_format` (conversion dispatcher) |
| `ft_putchar.c` | Writes one character |
| `ft_putstr.c` | Writes a string |
| `ft_putnbr.c` | Writes a signed decimal number |
| `ft_putnbru.c` | Writes an unsigned decimal number |
| `ft_puthex.c` | Writes a number in base 16 (lower or upper case) |
| `ft_puthexp.c` | Writes a pointer (`0x` + base 16) |
| `Makefile` | Builds `libftprintf.a` |

## Instructions

### Compilation

The library is compiled with `cc` and the flags `-Wall -Wextra -Werror`, then archived with `ar`.

```sh
make          # builds libftprintf.a at the root of the repository
make clean    # removes the object files
make fclean   # removes the object files and libftprintf.a
make re       # fclean + all
```

The `Makefile` does not relink: running `make` twice does nothing the second time.

### Usage

Include the header in your code and link your program against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hello %s, you are %d years old! (%x)\n", "world", 42, 255);
	ft_printf("%d characters printed\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o demo
./demo
```

### Comparing with the original

Since `ft_printf` is meant to behave like `printf`, the simplest test is to call both with the same arguments and compare the output **and** the returned value:

```c
int	a = ft_printf("[%s|%d|%u|%x|%X|%p|%%]\n", "42", -42, 42u, 255u, 255u, &a);
int	b = printf("[%s|%d|%u|%x|%X|%p|%%]\n", "42", -42, 42u, 255u, 255u, &a);
```

## Algorithm and data structures

### Algorithm

`ft_printf` makes a **single linear pass** over the format string, with an index `i` and a running total `r` of the characters written:

1. If the current character is not `%`, it is written as is.
2. If it is `%`, the next character is read and handed to `ft_format`, which dispatches to the helper matching the conversion (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%`) and returns how many characters that helper wrote.
3. Each return value is added to `r`, which is returned at the end.

The complexity is linear in the length of the output, and the code is **extensible**: supporting a new conversion means writing one helper function and adding one line in `ft_format`, without touching the main loop.

**Passing the `va_list`.** `ft_printf` calls `va_start` once, then passes the list to `ft_format` **by pointer** (`va_list *ap`). This way the `va_arg` calls made in the dispatcher advance the *same* list as the caller's, so arguments are consumed in order across the whole format string. No `va_copy` is needed, and `va_end` is called once at the end of `ft_printf`.

**Printing numbers recursively.** `ft_putnbr`, `ft_putnbru` and `ft_puthex` all use the same idea: if the number has more than one digit, first print `n / base` recursively, then print the last digit `n % base`. The most significant digit comes out first, so no temporary array, string or `malloc` is needed. The recursion depth is tiny and bounded (at most 10 decimal digits for a 32-bit number, 16 hexadecimal digits for a 64-bit one). Every helper returns the number of characters it wrote, so the count simply accumulates on the way back up.

**Edge cases.**

- `INT_MIN` cannot be negated (`-n` would overflow an `int`), so `ft_putnbr` handles `-2147483648` separately by writing the literal string.
- `%x`, `%X` and `%p` share `ft_puthex`: the character `c` selects the digit table (`"0123456789abcdef"` or `"0123456789ABCDEF"`), and the argument is an `unsigned long` so that it is wide enough for a pointer on a 64-bit system.
- `%p` prints `0x` followed by the address, and `(nil)` for a `NULL` pointer. `%s` prints `(null)` for a `NULL` string. Both match the glibc behaviour.

### Data structures

There is **no dynamic data structure**: no `malloc`, no list, no buffer. The only state is the `va_list`, a few `int` counters and constant strings used as digit tables. This follows from the subject (no buffer management) and has two benefits: there is nothing to free, so no memory leak is possible, and the logic stays easy to read. The trade-off is performance: one `write` system call per character is slower than the buffered original, which is acceptable for this project.

## Resources

### References

- `man 3 printf` — the behaviour to reproduce
- `man 3 stdarg` — `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write` — the only output primitive used
- `man 1 ar` — creating the static library
- [cppreference — Variadic arguments](https://en.cppreference.com/w/c/variadic)
- [cppreference — `printf` family](https://en.cppreference.com/w/c/io/fprintf)
- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html)
- Kernighan & Ritchie, *The C Programming Language*, section 7.3 "Variable-length Argument Lists"

### Use of AI

Claude (Anthropic) was used to draft this `README.md`: its structure, its wording and the written explanation of the algorithm, based on the project subject and on my source code.
*This activity has been created as part of the 42 curriculum by colauren.*

# ft_printf

> Because `ft_putnbr()` and `ft_putstr()` aren't enough.

## Description

`ft_printf` is a re-implementation of the C standard library function `printf()`. The goal of the project is to discover **variadic functions** in C (`va_list`, `va_start`, `va_arg`, `va_end`) and to structure a program so that it stays readable and easy to extend.

The project builds a static library, `libftprintf.a`, which exposes a single public function:

```c
int	ft_printf(const char *format, ...);
```

Like the original, `ft_printf` writes to the standard output and returns the **number of characters printed**. It returns `-1` if `format` is `NULL`. Following the subject, the buffer management of the original `printf()` is **not** reimplemented: every character is sent straight to `write(1, ...)`.

### Supported conversions

| Specifier | Prints | Helper |
|-----------|--------|--------|
| `%c` | a single character | `ft_putchar` |
| `%s` | a string (`(null)` if the pointer is `NULL`) | `ft_putstr` |
| `%p` | a `void *` in hexadecimal, prefixed with `0x` (`(nil)` if the pointer is `NULL`) | `ft_puthexp` |
| `%d` / `%i` | a signed decimal integer (base 10) | `ft_putnbr` |
| `%u` | an unsigned decimal integer (base 10) | `ft_putnbru` |
| `%x` | an unsigned integer in lowercase hexadecimal | `ft_puthex` |
| `%X` | an unsigned integer in uppercase hexadecimal | `ft_puthex` |
| `%%` | a percent sign | `ft_putchar` |

Flags, field width and precision are not handled (they are not part of the mandatory part). `%p` with a `NULL` pointer prints `(nil)` to match the behaviour of `printf` with glibc on Linux; macOS prints `0x0` instead.

### Project structure

| File | Role |
|------|------|
| `ft_printf.h` | Header: includes and prototypes |
| `ft_printf.c` | `ft_printf` (main loop) and `ft_format` (conversion dispatcher) |
| `ft_putchar.c` | Writes one character |
| `ft_putstr.c` | Writes a string |
| `ft_putnbr.c` | Writes a signed decimal number |
| `ft_putnbru.c` | Writes an unsigned decimal number |
| `ft_puthex.c` | Writes a number in base 16 (lower or upper case) |
| `ft_puthexp.c` | Writes a pointer (`0x` + base 16) |
| `Makefile` | Builds `libftprintf.a` |

## Instructions

### Compilation

The library is compiled with `cc` and the flags `-Wall -Wextra -Werror`, then archived with `ar`.

```sh
make          # builds libftprintf.a at the root of the repository
make clean    # removes the object files
make fclean   # removes the object files and libftprintf.a
make re       # fclean + all
```

The `Makefile` does not relink: running `make` twice does nothing the second time.

### Usage

Include the header in your code and link your program against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	n;

	n = ft_printf("Hello %s, I am %d years old (%x)\n", "world", 42, 255);
	ft_printf("%d characters printed\n", n);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o demo
./demo
```

### Comparing with the original

Since `ft_printf` is meant to behave like `printf`, the simplest test is to call both with the same arguments and compare the output **and** the returned value:

```c
int	a = ft_printf("[%s|%d|%u|%x|%X|%p|%%]\n", "42", -42, 42u, 255u, 255u, &a);
int	b = printf("[%s|%d|%u|%x|%X|%p|%%]\n", "42", -42, 42u, 255u, 255u, &a);
```

## Algorithm and data structures

### Algorithm

`ft_printf` makes a **single linear pass** over the format string, with an index `i` and a running total `r` of the characters written:

1. If the current character is not `%`, it is written as is.
2. If it is `%`, the next character is read and handed to `ft_format`, which dispatches to the helper matching the conversion (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%`) and returns how many characters that helper wrote.
3. Each return value is added to `r`, which is returned at the end.

The complexity is linear in the length of the output, and the code is **extensible**: supporting a new conversion means writing one helper function and adding one line in `ft_format`, without touching the main loop.

**Passing the `va_list`.** `ft_printf` calls `va_start` once, then passes the list to `ft_format` **by pointer** (`va_list *ap`). This way the `va_arg` calls made in the dispatcher advance the *same* list as the caller's, so arguments are consumed in order across the whole format string. No `va_copy` is needed, and `va_end` is called once at the end of `ft_printf`.

**Printing numbers recursively.** `ft_putnbr`, `ft_putnbru` and `ft_puthex` all use the same idea: if the number has more than one digit, first print `n / base` recursively, then print the last digit `n % base`. The most significant digit comes out first, so no temporary array, string or `malloc` is needed. The recursion depth is tiny and bounded (at most 10 decimal digits for a 32-bit number, 16 hexadecimal digits for a 64-bit one). Every helper returns the number of characters it wrote, so the count simply accumulates on the way back up.

**Edge cases.**

- `INT_MIN` cannot be negated (`-n` would overflow an `int`), so `ft_putnbr` handles `-2147483648` separately by writing the literal string.
- `%x`, `%X` and `%p` share `ft_puthex`: the character `c` selects the digit table (`"0123456789abcdef"` or `"0123456789ABCDEF"`), and the argument is an `unsigned long` so that it is wide enough for a pointer on a 64-bit system.
- `%p` prints `0x` followed by the address, and `(nil)` for a `NULL` pointer. `%s` prints `(null)` for a `NULL` string. Both match the glibc behaviour.

### Data structures

There is **no dynamic data structure**: no `malloc`, no list, no buffer. The only state is the `va_list`, a few `int` counters and constant strings used as digit tables. This follows from the subject (no buffer management) and has two benefits: there is nothing to free, so no memory leak is possible, and the logic stays easy to read. The trade-off is performance: one `write` system call per character is slower than the buffered original, which is acceptable for this project.

## Resources

### References

- `man 3 printf` — the behaviour to reproduce
- `man 3 stdarg` — `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write` — the only output primitive used
- `man 1 ar` — creating the static library
- [cppreference — Variadic arguments](https://en.cppreference.com/w/c/variadic)
- [cppreference — `printf` family](https://en.cppreference.com/w/c/io/fprintf)
- [GNU Make manual](https://www.gnu.org/software/make/manual/make.html)
- Kernighan & Ritchie, *The C Programming Language*, section 7.3 "Variable-length Argument Lists"

### Use of AI

Claude (Anthropic) was used to draft this `README.md`: its structure, its wording and the written explanation of the algorithm, based on the project subject and on my source code.
AI was not used for the C code of the project.
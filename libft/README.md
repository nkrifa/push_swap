*This activity has been created as part of the 42 curriculum by colauren.*

# Libft

## Description

Libft is the first project of the 42 common core. Its goal is to build, from scratch, a personal static C library (`libft.a`) that gathers re-implementations of standard C library functions, a set of additional utility functions, and a small toolkit to manipulate linked lists. The library is then reused in the following projects of the curriculum, so that every function is written once, understood in depth and tested thoroughly.

The project is written in C, follows the 42 Norm, and only relies on three external functions: `malloc`, `free` and `write`. Every function that allocates memory must report allocation failures cleanly and must not leak.

### Library content

The library is organised in three parts.

#### Part 1 — Re-implementation of libc functions

| Function | Description |
| --- | --- |
| `ft_isalpha` | Checks whether a character is alphabetic. |
| `ft_isdigit` | Checks whether a character is a decimal digit. |
| `ft_isalnum` | Checks whether a character is alphanumeric. |
| `ft_isascii` | Checks whether a value fits in the ASCII table. |
| `ft_isprint` | Checks whether a character is printable. |
| `ft_strlen` | Returns the length of a string. |
| `ft_memset` | Fills a memory area with a constant byte. |
| `ft_bzero` | Sets a memory area to zero. |
| `ft_memcpy` | Copies a memory area (areas must not overlap). |
| `ft_memmove` | Copies a memory area, even when areas overlap. |
| `ft_strlcpy` | Size-bounded string copy; returns the length of the source. |
| `ft_strlcat` | Size-bounded string concatenation; returns the length it tried to create. |
| `ft_toupper` | Converts a lowercase letter to uppercase. |
| `ft_tolower` | Converts an uppercase letter to lowercase. |
| `ft_strchr` | Finds the first occurrence of a character in a string. |
| `ft_strrchr` | Finds the last occurrence of a character in a string. |
| `ft_strncmp` | Compares at most `n` characters of two strings. |
| `ft_memchr` | Looks for a byte in a memory area. |
| `ft_memcmp` | Compares two memory areas. |
| `ft_strnstr` | Locates a substring within the first `len` characters of a string. |
| `ft_atoi` | Converts the beginning of a string to an `int`. |
| `ft_calloc` | Allocates zero-initialised memory. |
| `ft_strdup` | Duplicates a string in newly allocated memory. |

#### Part 2 — Additional functions

| Function | Description |
| --- | --- |
| `ft_substr` | Returns a new string extracted from a string, from a given index and up to a given length. |
| `ft_strjoin` | Returns a new string made of two concatenated strings. |
| `ft_strtrim` | Returns a copy of a string without the given set of characters at its beginning and end. |
| `ft_split` | Splits a string using a delimiter character; returns a `NULL`-terminated array of new strings. |
| `ft_itoa` | Converts an integer to a newly allocated string. |
| `ft_strmapi` | Applies a function to each character (with its index) and returns the resulting new string. |
| `ft_striteri` | Applies a function to each character (with its index) of a string, in place. |
| `ft_putchar_fd` | Writes a character to a file descriptor. |
| `ft_putstr_fd` | Writes a string to a file descriptor. |
| `ft_putendl_fd` | Writes a string followed by a newline to a file descriptor. |
| `ft_putnbr_fd` | Writes an integer to a file descriptor. |

#### Bonus — Linked lists

The list functions work on the following structure, defined in `libft.h`:

```c
typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;
```

| Function | Description |
| --- | --- |
| `ft_lstnew` | Creates a new element holding the given content. |
| `ft_lstadd_front` | Adds an element at the beginning of a list. |
| `ft_lstsize` | Counts the elements of a list. |
| `ft_lstlast` | Returns the last element of a list. |
| `ft_lstadd_back` | Adds an element at the end of a list. |
| `ft_lstdelone` | Frees one element's content with a given function, then the element itself. |
| `ft_lstclear` | Deletes and frees a whole list, and sets its pointer to `NULL`. |
| `ft_lstiter` | Applies a function to the content of every element. |
| `ft_lstmap` | Builds a new list by applying a function to every element's content; cleans up on allocation failure. |

### Technical choices

- The library is compiled with `cc -Wall -Wextra -Werror`.
- Only `malloc`, `free` and `write` are used from the standard library.
- Functions that allocate memory check every allocation and free what was already allocated if one fails.
- The linked-list functions never modify the original list unless this is their purpose (for example, `ft_lstmap` leaves its input untouched).

## Instructions

### Requirements

- A C compiler (`cc`)
- `make`

### Compilation

From the root of the repository:

```sh
make          # builds libft.a
make clean    # removes the object files
make fclean   # removes the object files and libft.a
make re       # fclean, then rebuilds everything
```

### Usage

Include the header in your source file and link against the library:

```c
#include "libft.h"

int	main(void)
{
	char	**words;
	int		i;

	words = ft_split("hello 42 world", ' ');
	if (!words)
		return (1);
	i = 0;
	while (words[i])
	{
		ft_putendl_fd(words[i], 1);
		free(words[i]);
		i++;
	}
	free(words);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c -L. -lft -o demo
./demo
```

### Testing

The library was tested with an external tester ([libftTester by Tripouille](https://github.com/Tripouille/libftTester)) and with Valgrind to detect invalid memory accesses and leaks.

## Resources

### References

- [Linux man pages](https://man7.org/linux/man-pages/) — reference for the behaviour of every re-implemented libc function (`man 3 strlcpy`, `man 3 strnstr`, `man 3 atoi`, etc.).
- [The GNU C Library reference manual](https://www.gnu.org/software/libc/manual/)
- [cppreference — C standard library](https://en.cppreference.com/w/c)
- Brian W. Kernighan and Dennis M. Ritchie, *The C Programming Language*.
- [Linked list (Wikipedia)](https://en.wikipedia.org/wiki/Linked_list) — for the bonus part.
- [Valgrind documentation](https://valgrind.org/docs/manual/)
- The 42 Norm and the Libft subject provided by the school.

### Use of AI

AI (Claude, by Anthropic) was used as a debugging and learning assistant during this project, not to write the library from scratch. It was used for the following tasks:

- Running my functions against a reconstruction of the libftTester test cases and explaining why tests failed (`ft_strlcat`, `ft_strnstr`, `ft_atoi`, `ft_split`, `ft_putendl_fd`, `ft_lstlast`, `ft_lstadd_back`, `ft_lstiter`, `ft_lstmap`).
- Reading and interpreting Valgrind and AddressSanitizer reports (invalid reads, buffer overflows, uninitialised values).
- Drafting this README.

All code in the repository was reviewed and is understood by its author.
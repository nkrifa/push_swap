_This project has been created as part of the 42 curriculum by colauren._

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor one line at a time. Each call returns the next line (including its terminating `\n`, except for a last line that has none), and `NULL` once there is nothing left to read or if an error occurs.

```c
char *get_next_line(int fd);
```

The goal of the project is to learn how to:

- read from a file descriptor with `read()` using a fixed-size buffer (`BUFFER_SIZE`);
- keep data between two function calls with a static variable;
- manage dynamic memory carefully (every returned line is heap-allocated, and nothing may leak).

The function works on regular files as well as on the standard input.

### Files

| File | Content |
|------|---------|
| `get_next_line.c` | Main logic: `get_next_line`, `read_fd`, `ft_line`, `ft_next`, `ft_free` |
| `get_next_line_utils.c` | Helpers: `ft_strjoin`, `ft_strlcpy`, `ft_calloc`, `ft_strlen`, `ft_strrchr` |
| `get_next_line.h` | Prototypes, includes and default `BUFFER_SIZE` |

## Instructions

### Compilation

There is no Makefile: the function is meant to be compiled together with your own program.

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

`BUFFER_SIZE` is the number of bytes requested at each `read()` call. It can be changed freely (1, 42, 9999, 10000000...). If the flag is omitted, the default value defined in `get_next_line.h` is used (1).

### Usage example

```c
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

To read from the standard input, simply pass `0` as the file descriptor.

> Every line returned by `get_next_line` must be `free()`d by the caller.

## Algorithm

### How it works

The function relies on a single `static char *buffer` (the "stash"), which survives between calls and holds the characters already read but not yet returned.

Each call to `get_next_line(fd)` goes through 4 steps:

1. **Checks** – return `NULL` if `fd < 0`, if `BUFFER_SIZE <= 0`, or if `read(fd, 0, 0)` fails (invalid or closed descriptor).
2. **Fill the stash** (`read_fd`) – while the stash does not contain a `\n` and `read()` still returns data, read `BUFFER_SIZE` bytes into a temporary buffer and append them to the stash (`ft_free` joins the two strings and frees the old stash).
3. **Extract the line** (`ft_line`) – copy everything up to and including the first `\n` (or up to the end of the stash if there is no `\n`) into a newly allocated string. If the stash is empty, there is nothing left: the stash is freed and `NULL` is returned.
4. **Keep the rest** (`ft_next`) – build a new stash containing only what comes after the `\n`, free the old one, and store the result in the static variable for the next call. If nothing remains, the stash becomes `NULL`.

```
stash: ""            read -> "hel"     read -> "hello\nwo"   ('\n' found, stop reading)
line : "hello\n"     stash -> "wo"     (kept for the next call)
```

### Why this approach

- **Reads as little as possible**: reading stops as soon as a `\n` is in the stash, so the whole file is never loaded at once, as required by the subject. A line that is already in the stash is returned without calling `read()` again.
- **Static variable instead of a global**: globals are forbidden, and a static local variable is the simplest way to remember the leftover characters between two calls.
- **Works with any `BUFFER_SIZE`**: the stash grows dynamically, so a line can be longer than the buffer (small `BUFFER_SIZE`) and a single `read()` can contain several lines (large `BUFFER_SIZE`).
- **Simple memory ownership**: the caller owns the returned line, the function owns the stash. Each helper frees the string it replaces, which keeps the code readable and avoids leaks.

### Limits

- With a very small `BUFFER_SIZE` (e.g. 1), long lines cause many `read()` calls and many re-allocations of the stash, so it is slower — but still correct.
- Only one file descriptor is handled at a time (one static stash). Alternating between several fds is not supported (bonus part).
- As stated in the subject, reading a binary file, or a file modified between two calls, is undefined behavior.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- [Static variables in C – GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptor – Wikipedia](https://en.wikipedia.org/wiki/File_descriptor)
- 42 peers, for discussions about the static stash and edge cases.

### Use of AI

AI (Claude) was used only to help write and structure this README. The code of the function was written without AI.
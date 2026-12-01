*This project has been created as part of the 42 curriculum by jbalayan.*

# Get Next Line

## Description

Get Next Line is a C project that implements `char *get_next_line(int fd)`.
The function returns one line from a file descriptor each time it is called.
The returned string includes the `\n` character when one is present.
It returns `NULL` at the end of the file or when an error occurs.

This repository contains the **mandatory part** of the 42 Get Next Line project.
The main concepts are file descriptors, `read()`, static variables, and dynamic memory.

## Project Files

The mandatory files are placed at the root of the repository:

- `get_next_line.c` — reads data, extracts a line, and preserves unread text.
- `get_next_line_utils.c` — string and memory helper functions.
- `get_next_line.h` — function declarations and the default `BUFFER_SIZE`.
- `README.md` — project instructions and documentation.

`main.c` and `test.sh` below are **local testing examples**, not mandatory submission files.

## Instructions

Use `cc` to compile the project with `-Wall -Wextra -Werror`.
You can change the buffer size at compile time using `-D BUFFER_SIZE=n`.
The header also defines a default `BUFFER_SIZE` of `42` when none is supplied.

To compile just the implementation files (without a test `main.c`):

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 -c get_next_line.c get_next_line_utils.c
```

To remove the generated object files:

```sh
rm -f *.o
```

### Example `main.c` for testing

Create a temporary file named `main.c` and copy this example. It accepts the
input filename from the command line rather than hard-coding `text.txt`.

```c
#include "get_next_line.h"
#include <stdio.h>
#include <fcntl.h>

int main(int argc, char **argv)
{
    int fd;
    char *line;

    if (argc != 2)
        return (1);
    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line != NULL)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

### Example `test.sh` Bash script

Create a temporary file named `test.sh`:

```bash
#!/bin/bash

if [ -n "$1" ]; then
   SIZE="-D BUFFER_SIZE=$1"
fi
cc -Wall -Wextra -Werror $SIZE \
get_next_line.c get_next_line_utils.c "$2" -o test && ./test "$3"
```

Run it using **three arguments**:

```sh
bash test.sh 42 main.c file.txt
```

- `42` is the buffer size (`$1`).
- `main.c` is your test program (`$2`).
- `file.txt` is the input file to read (`$3`).

Other examples:

```sh
bash test.sh 1 main.c file.txt
bash test.sh 9999 main.c long.txt
bash test.sh 42 main.c /dev/stdin
```

For the `/dev/stdin` example, type on the keyboard and press Enter. Press
**Ctrl+D** when finished to signal EOF. You can also compile and run manually:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o test
./test file.txt
```

Remove the test executable when done:

```sh
rm -f test
```

Check the mandatory source and header files with Norminette:

```sh
norminette get_next_line.c get_next_line_utils.c get_next_line.h
```

## Function Behavior

- **Prototype:** `char *get_next_line(int fd);`
- **Input:** an open file descriptor, including standard input (`fd = 0`).
- **Return:** a newly allocated line, or `NULL` when no line remains or on error.
- Lines include their ending `\n`, except a final line that does not end in `\n`.
- The calling program must `free()` every non-`NULL` returned line.


## Algorithm and Design Choices

1. **Keep unread data:** `get_next_line()` uses a local `static char *str` to
   remember data between calls. A read operation might collect part of the next
   line, so this data must not be lost when the function returns.
2. **Read chunks:** `ft_read_to_newline()` allocates a temporary buffer of
   `BUFFER_SIZE + 1` bytes, reads using `read()`, and stops when the stored data
   contains a newline or the end of the file is reached.
3. **Expand the stored string:** `ft_realloc()` uses `malloc()` to allocate
   enough space for the previous data and the new chunk, copies the previous
   characters, and frees the old allocation. Despite its name, it does not
   call the prohibited library function `realloc()`. `ft_strjoin()` adds the
   new characters to the stored string.
4. **Extract one line:** `ft_extract_line()` allocates a new string containing
   the next line, including the newline character if present.
5. **Keep the remainder:** `ft_keep_rest()` moves any unread characters after
   the extracted line to the beginning of the stored string. If nothing is
   left, it frees that memory. On errors, the main function frees its stored
   data and returns `NULL`.

**Why this approach?** It allows a file to be processed one line at a time
without reading the entire file first. The static variable preserves unused
characters, and dynamic allocation supports lines longer than `BUFFER_SIZE`.
The implementation uses only the permitted external functions `read()`,
`malloc()`, and `free()`; it does not use `libft`, `lseek()`, or global variables.

## Testing

Useful cases include empty files, single-character files, multiple lines,
consecutive newlines, no newline at EOF, long lines, standard input, invalid
file descriptors, and repeated calls after EOF. Try different buffer sizes,
including `1`, `42`, `9999`, and `10000000`, and check for memory leaks and
invalid memory access.

Third-party test suite (optional):
[Tripouille's gnlTester](https://github.com/Tripouille/gnlTester).

## Scope and Limitations

This README documents the **mandatory** implementation. It uses one static
string and does not support alternating among multiple file descriptors;
that is a bonus requirement. The subject states that behavior is undefined
for binary files and in certain cases where a file changes between calls.
With very long lines and a very small `BUFFER_SIZE`, repeatedly allocating
and copying the stored string can be slow.

## Resources

1. **42 — Get Next Line, Subject v14.3.** Official project PDF distributed
   through the 42 campus/intranet (the subject provided for this project).
2. **Linux manual — `read(2)`**: [man7.org/linux/man-pages/man2/read.2.html](https://man7.org/linux/man-pages/man2/read.2.html).
3. **Linux manual — `malloc(3)` and `free(3)`**: [man7.org/linux/man-pages/man3/malloc.3.html](https://man7.org/linux/man-pages/man3/malloc.3.html).
4. **cppreference — C storage duration (including `static`)**: [en.cppreference.com/w/c/language/storage_duration.html](https://en.cppreference.com/w/c/language/storage_duration.html).
5. **42 School — Norminette**: [github.com/42School/norminette](https://github.com/42School/norminette).
6. **Tripouille — gnlTester**: [github.com/Tripouille/gnlTester](https://github.com/Tripouille/gnlTester).

### AI Usage

AI was used to help review the project subject, suggest and interpret test
cases, discuss code behavior and performance, and organize and edit this
README, including the local testing examples that the author of this project did while testing this project.
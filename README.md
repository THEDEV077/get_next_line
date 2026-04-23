*This project has been created as part of the 42 curriculum by \<your_login\>.*

# get_next_line

## Description

`get_next_line` is a C function that reads and returns one line at a time from a given file descriptor. Each successive call to the function picks up where the last one left off, allowing a caller to iterate through a file or standard input line by line without loading the entire content into memory at once.

The key learning goal of this project is understanding **static variables** in C — variables that persist their value between function calls — and how they can be used to maintain reading state across multiple invocations.

The function signature is:

```c
char *get_next_line(int fd);
```

- Returns the next line (including the terminating `\n`, if present) on success.
- Returns `NULL` when there is nothing left to read or when an error occurs.

## Instructions

### Compilation

The project requires the `-D BUFFER_SIZE=n` flag to set the internal read buffer size at compile time. You may choose any default value; here are some examples:

```bash
# Compile with a buffer size of 42
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c -o gnl

# Compile without explicitly setting BUFFER_SIZE (uses the default defined in the header)
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c -o gnl
```

### Files

| File | Role |
|---|---|
| `get_next_line.h` | Header — contains the function prototype and includes |
| `get_next_line.c` | Core logic of the `get_next_line` function |
| `get_next_line_utils.c` | Helper functions used by the main file |

All files must be placed at the **root of the repository**.

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

## Algorithm

### Approach: Static Buffer with Leftover Accumulation

The function uses a `static` character pointer to retain any data that was read from the file descriptor but not yet returned to the caller (the "leftover").

The algorithm works as follows:

1. **Read in chunks** — On each call, `read()` is used to pull up to `BUFFER_SIZE` bytes from the file descriptor into a temporary buffer. These chunks are appended to the leftover string.
2. **Search for a newline** — After each read, the accumulated string is scanned for a `\n` character.
3. **Extract the line** — Once a newline is found (or EOF is reached), everything up to and including the `\n` is extracted and returned as the current line.
4. **Preserve the remainder** — Any bytes that were read beyond the returned line are saved back into the static variable, so they are available on the next call without re-reading from the file descriptor.
5. **Handle EOF** — If `read()` returns 0 and no data remains in the leftover, the function returns `NULL`.

**Why this approach?**

Reading byte by byte would be correct but extremely inefficient due to the overhead of one `read()` syscall per character. Reading the entire file at once ignores the project requirement to return as little as necessary per call, and breaks behavior for non-regular file descriptors like standard input (which may block indefinitely). The chunk-based approach with a static leftover balances efficiency and correctness: it minimises syscall overhead while correctly handling any `BUFFER_SIZE`, any line length, and any file descriptor type.

This design also handles edge cases naturally:
- A `BUFFER_SIZE` of 1 works correctly (one byte read per call).
- Very large buffer sizes work correctly (excess bytes are preserved in the leftover).
- Files that do not end with `\n` are handled by returning the final content without a trailing newline before returning `NULL`.

## Resources

- [`read(2)` man page](https://man7.org/linux/man-pages/man2/read.2.html) — system call used to read bytes from a file descriptor.
- [`open(2)` man page](https://man7.org/linux/man-pages/man2/open.2.html) — opening files and obtaining file descriptors.
- [Static variables in C — GeeksforGeeks](https://www.geeksforgeeks.org/static-variables-in-c/) — explanation of how static local variables retain their value between calls.
- [File descriptors explained](https://www.bottomupcs.com/file_descriptors.xhtml) — overview of what file descriptors are and how they work in Unix.

### AI Usage

AI was not used to write or generate any code for this project. The 42 curriculum guidelines for this foundational phase require students to reason through and implement solutions independently in order to build genuine problem-solving skills.

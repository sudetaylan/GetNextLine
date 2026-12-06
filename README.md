# get_next_line

A C function that reads a file **one line at a time**, built as part of the
42 İstanbul curriculum.

```c
char *get_next_line(int fd);
```

Each call returns the next line from the file descriptor `fd`, including the
trailing `\n` (if there is one). It returns `NULL` when there is nothing left to read
or an error occurs. The caller is responsible for freeing the returned line.

## Example

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int   fd = open("file.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` sets how many bytes are read per `read()` call. It can be changed at
compile time with `-D BUFFER_SIZE=n` (default: 15). The function works with any
buffer size, from 1 byte to very large values.

## How it works

The key idea is a **static variable** that keeps leftover data between calls.

1. **Read:** call `read()` in chunks of `BUFFER_SIZE` bytes and append them to the
   leftover data until a `\n` is found or the end of the file is reached.
2. **Extract:** copy everything up to and including the first `\n`. This is the line returned.
3. **Keep the rest:** save whatever comes after the `\n` in the static variable,
   so the next call starts from there instead of reading it again.

Temporary buffers are freed after each step, and all memory is released on read errors.

## Bonus: multiple file descriptors

The bonus version (`*_bonus.c`) can read from **several files at the same time**
without mixing up their lines. Instead of a single static buffer, it keeps an array of
buffers indexed by file descriptor, so each open file remembers its own position.

```c
get_next_line(fd1);   // line 1 of file A
get_next_line(fd2);   // line 1 of file B
get_next_line(fd1);   // line 2 of file A
```

## Files

```
get_next_line.c / .h              # main function
get_next_line_utils.c             # helpers: strlen, strchr, strjoin
get_next_line_bonus.c / .h        # multiple file descriptor version
get_next_line_utils_bonus.c       # helpers for the bonus version
```

## Author

**staylan**, 42 İstanbul

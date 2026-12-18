*This activity has been created as part of the 42 curriculum by raaalali.*

# get_next_line

![C](https://img.shields.io/badge/language-C-A8B9CC?style=flat-square&logo=c&logoColor=black)
![syscall](https://img.shields.io/badge/I%2FO-read(2)-38bdf8?style=flat-square)

Returns one line per call from any file descriptor (files, pipes, `stdin`), including the trailing `\n` when there is one. Reads happen in chunks of `BUFFER_SIZE`, and whatever is left past the newline is kept in a static buffer for the next call.

## Usage

Save this example as `main.c`. It reads standard input and frees every returned line:

```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;

    line = get_next_line(STDIN_FILENO);
    while (line != NULL)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(STDIN_FILENO);
    }
    return (0);
}
```

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o read_lines
printf 'first\nsecond\n' | ./read_lines
```

The caller owns each returned line and must free it. This version uses one static
stash: finish reading one descriptor before switching to another; interleaved
reads from different descriptors are not supported.

`BUFFER_SIZE` defaults to 42 and works from 1 to very large values. The function returns `NULL` at end of file or on a read or allocation error.

## How it works

```
get_next_line(fd)
 ├─ fill_buffer    read(2) chunks and append until the stash holds '\n' or EOF
 ├─ retreive_line  copy up to and including the first '\n' into a new string
 └─ shift_buffer   drop the returned line, keep the remainder for the next call
```

- **One allocation per read buffer**: `fill_buffer` allocates a `BUFFER_SIZE + 1` scratch buffer once per call and frees it on every exit path.
- **No leaks on error**: a failed `read` or `malloc` frees both the scratch buffer and the stash (`free_all`) and resets state.
- **Empty remainder is released**: when nothing follows the newline, the stash is freed instead of kept as an empty string.

## Files

| File | Contents |
| --- | --- |
| `get_next_line.c` | public function and the three static helpers above |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strdup`, `ft_strjoin` (frees its first argument), `free_all` |
| `get_next_line.h` | prototypes and default `BUFFER_SIZE` |

## Resources

- 42 subject, `man 2 read`, `man 3 malloc`

## AI usage

The original code was implemented manually. AI assisted subsequent memory-management fixes, regression tests and documentation; changes were validated with the regression checks.

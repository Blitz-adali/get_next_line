/* Compile the GNL sources with -Dmalloc=tracked_malloc -Dfree=tracked_free,
   then link this file without those macros. Run with argument 1 or 3. */
#include "get_next_line.h"
#include <assert.h>
#include <string.h>

static int calls;
static int fail_at;
static int live;

void *tracked_malloc(size_t size)
{
    void *p;
    if (++calls == fail_at)
        return (NULL);
    p = malloc(size);
    if (p)
        live++;
    return (p);
}

void tracked_free(void *p)
{
    if (p)
        live--;
    free(p);
}

int main(int argc, char **argv)
{
    int fds[2];
    char *line;

    assert(argc == 2 && pipe(fds) == 0);
    assert(write(fds[1], "first\nsecond\n", 13) == 13);
    close(fds[1]);
    if (atoi(argv[1]) == 1)
    {
        line = get_next_line(fds[0]);
        assert(line && strcmp(line, "first\n") == 0);
        tracked_free(line);
        calls = 0;
        fail_at = 1;
    }
    else
        fail_at = 3;
    line = get_next_line(fds[0]);
    assert(line == NULL);
    assert(live == 0);
    fail_at = 0;
    assert(get_next_line(fds[0]) == NULL);
    assert(live == 0);
    close(fds[0]);
    return (0);
}

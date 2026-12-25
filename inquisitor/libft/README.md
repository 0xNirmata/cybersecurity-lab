# libft

English | [Français](README.fr.md)

A static C library (`libft.a`) with libc-style functions, string arrays, linked lists, `ft_printf` and `get_next_line`.

## Context

This is the libft from the 42 curriculum. The copy in this directory is built and linked by `inquisitor`.

## How it works

`include/libft.h` is the only public header. The `Makefile` compiles every `.c` file found under `src/` and archives the objects into `libft.a`.

| Directory | Content                                                                                         |
| --------- | ----------------------------------------------------------------------------------------------- |
| `ctype`   | character tests and case conversion                                                             |
| `string`  | search, copy, compare, split, join, trim, number conversion                                     |
| `memory`  | fill, copy, search, compare, `ft_calloc` with a multiplication overflow check                   |
| `io`      | output to a file descriptor                                                                     |
| `array`   | length, copy, append and print for NULL-terminated `char **` arrays                             |
| `list`    | singly linked list (`t_list`)                                                                   |
| `printf`  | `ft_printf`: writes to standard output, handles `%c %s %p %d %i %u %x %X %%`, no flags or width |
| `gnl`     | `get_next_line`: returns the next line of a file descriptor                                     |

`get_next_line` reads blocks of `BUFFER_SIZE` bytes (10 by default) until its buffer holds a newline or the file ends. It returns the first line and keeps the rest for the next call. That buffer is a single static variable, shared by all descriptors. To change the read size, run `make re CPPFLAGS="-Iinclude -DBUFFER_SIZE=1024"`.

## Dependencies

- C compiler available as `cc`
- `make`, `ar`, `find`

## Build and usage

Run these commands in this directory. The commands after `make` compile and run a program that prints each input line after its length, newline included.

```bash
make
cat > main.c <<'EOF'
#include "libft.h"

int main(void)
{
    char    *line;

    while ((line = get_next_line(0)) != NULL)
    {
        ft_printf("%d %s", (int)ft_strlen(line), line);
        free(line);
    }
    return (0);
}
EOF
cc -Wall -Wextra -Werror -Iinclude main.c -L. -lft -o a.out
printf 'first line\nsecond\n' | ./a.out
```

`make clean` removes `obj/`, `make fclean` also removes `libft.a`.

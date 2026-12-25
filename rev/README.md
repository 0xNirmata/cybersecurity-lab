# rev

English | [Français](README.fr.md)

A reverse engineering exercise in three levels: Linux binaries that ask for a key, which has to be found by analysing them.

## Context

This is a project from the 42 cybersecurity piscine.

## How it works

Each level is one ELF executable. It prompts for a key, then prints `Good job.` or `Nope.`

The work of a level is to analyse the binary, find a key it accepts and rewrite its check in C. There is one directory per level:

| Directory | Binary   | Format        | Results of the analysis |
| --------- | -------- | ------------- | ----------------------- |
| `easy`    | `level1` | 32-bit x86    | `source.c`, `password`  |
| `medium`  | `level2` | 32-bit x86    | `source.c`, `password`  |
| `hard`    | `level3` | 64-bit x86-64 | none, the binary only   |

`source.c` is the check written in C and `password` holds the key.

## Dependencies

- Linux on x86-64
- 32-bit C library (`level1`, `level2`)
- `gcc` (to compile `source.c`)

## Build and usage

The binaries are provided already built. From the root of the repository, this starts the first level and waits for a key:

```bash
cd rev/easy
./level1
```

`rev/medium/level2` and `rev/hard/level3` start the same way.

To compile the C version of a level, for `easy` or `medium`:

```bash
cd rev/easy
gcc source.c -o /tmp/level1
/tmp/level1
```

The compiled program asks for a key in the same way.

# vaccine

English | [Français](README.fr.md)

An unfinished SQL injection scanner. The current draft is in Rust and prints its command-line arguments.

## Context

This is a project from the 42 cybersecurity piscine. It will be rewritten in C or C++; the language is not chosen yet.

## How it works

The code is a library (`src/lib.rs`) with a small binary (`src/main.rs`). The binary prints `Hello, world!`, `Passed args check` and the list of its arguments. It sends no request.

The library holds an argument parser in `src/cli/parse.rs`, which the binary does not call. It reads `-X GET` or `-X POST` (GET by default), `-o <file>`, `-h` and one URL, and returns a `Config` or a usage error. `src/error.rs` defines the error type.

The other modules (`url`, `http`, `scanner`, `techniques`, `engine`, `extract`, `report`) declare their files, and those files are empty. The test files in `tests/` are empty too.

## Dependencies

- Rust with `cargo`, edition 2024
- `make`

## Build and usage

```bash
make
./vaccine -X POST -o results.txt "http://localhost/page.php?id=1"
```

`make` builds a release binary with `cargo` and copies it to `./vaccine`. The second command prints the arguments it was given; it does not create `results.txt`.

`make debug` rebuilds without optimisation and `make fclean` removes the build output and the binary.

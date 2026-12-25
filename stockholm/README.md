# stockholm

English | [Français](README.fr.md)

A C++ program that encrypts and decrypts the files of `$HOME/infection`, modelled on the file-encryption step of the WannaCry ransomware.

## Context

This is a project from the 42 cybersecurity piscine. The program rewrites files and removes the originals: run it only on copies, in a disposable machine or account.

## How it works

The program walks `$HOME/infection` and its subdirectories. It selects the regular files whose extension is in the WannaCry list of `include/extensions.hpp`; the comparison is case-sensitive.

Each file is encrypted with AES-256-CBC through OpenSSL, with a random 16-byte IV. The IV and the ciphertext are written to a temporary file, which is renamed to the original name plus `.ft`. The original is then removed.

With `--reverse`, the program takes the `.ft` files, reads the IV from the first 16 bytes, decrypts, and restores the original name.

The AES key is the SHA-256 of a string compiled into the program. The key argument is only checked for length (16 characters or more), so it does not change the encryption: any argument that long decrypts the files.

## Dependencies

- C++17 compiler
- `make`
- OpenSSL development files
- Python 3 (for `test.py`, which creates a sample folder)

## Build and usage

```bash
make
python3 test.py
./stockholm 0123456789abcdef
./stockholm --reverse 0123456789abcdef
```

`python3 test.py` fills `$HOME/infection` with sample files; it changes nothing if the folder already exists. The first `./stockholm` command encrypts the targeted files, the second restores them.

| Option                        | Effect                                            |
| ----------------------------- | ------------------------------------------------- |
| `-r <key>`, `--reverse <key>` | Decrypt; the key must come right after the option |
| `-s`, `--silent`              | Do not print the file names                       |
| `-h`, `--help`                | Print the usage line                              |
| `-v`, `--version`             | Print the version                                 |

`python3 test.py --clean` deletes `$HOME/infection` and everything in it. `make fclean` removes the object files and the binary.

## To do

- `src/Cipher.cpp:33`, `:139`: the key given on the command line is ignored. Lines 50 and 150 use a fixed password, so any key of 16 characters or more decrypts the files.
- `src/Cipher.cpp:121-135`: the write is not checked before the original file is deleted.

# ft_otp

English | [Français](README.fr.md)

A C program that stores a hexadecimal key in an encrypted file and computes a 6-digit time-based one-time password (TOTP) from it.

## Context

This is a project from the 42 cybersecurity piscine.

## How it works

`-g` reads the key file and checks that it holds at least 64 hexadecimal characters, in an even number. It encrypts that text with AES-256-CBC (OpenSSL EVP) and a random 16-byte IV. It writes the IV followed by the ciphertext to `ft_otp.key` in the current directory.

`-k` decrypts such a file and computes the code, following RFC 4226 and RFC 6238:

1. Decode the hexadecimal text into bytes.
2. Divide the Unix time by 30 and write the result as 8 big-endian bytes.
3. Compute HMAC-SHA1 of those bytes with the key.
4. Apply dynamic truncation and print the result modulo 1000000, on 6 digits.

The AES key is meant to be a digest of a string compiled into the program, but `EVP_Digest` is called without a digest algorithm. The key buffer stays uninitialised, and `-k` can fail with `decryption failed`.

## Dependencies

- A C compiler and `make`
- OpenSSL development files (`libcrypto`)
- `openssl` command, to create the example key
- `oathtool`, optional, to compute a reference code

## Build and usage

```bash
make
openssl rand -hex 32 > key.hex
./ft_otp -g key.hex
./ft_otp -k ft_otp.key
oathtool --totp "$(cat key.hex)"
```

The second command creates a random 32-byte key written as 64 hexadecimal characters. `-g` stores it encrypted in `ft_otp.key`, and `-k` prints the current code when decryption succeeds. `oathtool` computes a code from the same key, for comparison.

`make debug` rebuilds with AddressSanitizer and UndefinedBehaviorSanitizer. `make fclean` removes the `build/` directory and the binary.

## To do

- `src/storage.c:22-23`: `EVP_Digest` is called with a `NULL` algorithm, so the AES key is never computed and `-k` cannot decrypt the stored key. It should receive SHA-256.

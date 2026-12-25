# cybersecurity-lab

English | [Français](README.fr.md)

Seven cybersecurity exercises in Python, C, C++, Rust and Docker: web scraping, one-time passwords, file encryption, ARP poisoning, reverse engineering, a Tor hidden service and SQL injection.

## Context

These are projects from the 42 cybersecurity piscine. Each directory is independent.

## How it works

**`arachnida`** (Python). `spider.py` crawls a site depth-first, stays on the starting domain and skips URLs already visited. It saves the `jpg`, `jpeg`, `png`, `gif` and `bmp` images it finds. Images are downloaded only with `-r`; without it the program exits without fetching anything. `scorpion.py` prints the size, the dates and the EXIF tags of image files.

**`ft_otp`** (C). `-g` checks a hexadecimal key of at least 64 characters and writes it to `ft_otp.key`, encrypted with AES-256-CBC. `-k` decrypts that file and computes a 6-digit TOTP: HMAC-SHA1 over the number of 30-second periods since 1970, then dynamic truncation. The AES key is meant to be a digest of a string compiled into the program, but `EVP_Digest` is called without a digest algorithm. The key buffer stays uninitialised, and `-k` can fail with `decryption failed`.

**`stockholm`** (C++). It walks `$HOME/infection` recursively and encrypts the files whose extension is in the list in `extensions.hpp`. Each file is encrypted with AES-256-CBC and a random IV, written to a temporary file, renamed with a `.ft` suffix, and the original is removed. `--reverse` does the opposite. The key argument must have at least 16 characters, but the AES key is the SHA-256 of a string compiled into the program.

**`inquisitor`** (C). It sends forged ARP replies to two hosts every second, so that their traffic goes through the attacking machine. A second thread captures TCP port 21 with libpcap and prints the FTP `STOR` and `RETR` commands, or every non-empty line with `-v`. On Ctrl-C it sends the real address pairs back to both hosts.

**`rev`** (C). Three binaries that ask for a key, to be reverse engineered. `easy` and `medium` hold the key and a C rewrite of the check; `hard` holds only the binary.

**`ft_onion`** (Docker). One container runs Nginx, an SSH server on port 4242 and Tor. Tor publishes both as an onion service and no port is published on the host. SSH accepts only a public key, for the user `ghost`.

**`vaccine`** (Rust draft, to be rewritten in C or C++). An unfinished SQL injection scanner. The program prints its arguments and sends no request. See [vaccine/README.md](vaccine/README.md).

## Dependencies

- `make`, a C compiler (`cc`, `gcc`) and a C++17 compiler (`c++`)
- OpenSSL development files (`ft_otp`, `stockholm`)
- libpcap development files (`inquisitor`)
- Python 3 (`arachnida`, `stockholm/test.py`), with `requests`, `beautifulsoup4` and `Pillow` for `arachnida`
- 32-bit C library (`rev`: `level1`, `level2`)
- Docker with Compose (`ft_onion`, `inquisitor` lab)
- Tor Browser, or `tor` with `torsocks` (to reach `ft_onion`)
- Rust with `cargo` (`vaccine`)

## Build and usage

Each block starts at the root of the repository.

### arachnida

```bash
python3 arachnida/ex00/spider.py -r -l 2 -p ./data https://example.com
python3 arachnida/ex01/scorpion.py photo.jpg
```

The first command reads the start page and the pages it links to on the same host, and saves their images in `./data`. The second prints the metadata of one image.

### ft_otp

```bash
cd ft_otp
make
printf '3132333435363738393031323334353637383930313233343536373839303132\n' > key.hex
./ft_otp -g key.hex
./ft_otp -k ft_otp.key
```

`-g` creates `ft_otp.key` in the current directory, `-k` reads it.

### stockholm

The program rewrites files in `$HOME/infection`. Run it only on copies, in a disposable machine or account.

```bash
cd stockholm
make
python3 test.py
./stockholm 0123456789abcdef
./stockholm --reverse 0123456789abcdef
```

`test.py` creates `$HOME/infection` with sample files if it does not exist. The first `./stockholm` run encrypts, the second decrypts. `--silent` stops the file names from being printed.

### inquisitor

`make` builds the binary. Run it only on a network you own or are allowed to test. Running it needs root and takes two IPv4 and MAC pairs: `./inquisitor <IP-src> <MAC-src> <IP-target> <MAC-target> [-v]`. The Docker lab has an FTP server, a client and an attacker:

```bash
cd inquisitor
make up
make run
```

In a second terminal, `make test` runs an FTP upload and download from the client, and `make down` stops the lab.

### rev

```bash
cd rev/easy
./level1 < password
gcc source.c -o /tmp/level1
/tmp/level1 < password
```

Both programs print `Good job.` `rev/medium` works the same way with `level2`. `level1` and `level2` are 32-bit.

### ft_onion

```bash
cd ft_onion
make
```

`make` builds and starts the container, then prints the onion address. `make onion` prints it again and `make down` stops the container. SSH needs the private key that matches `srcs/id_ed25519.pub`, which is not in the repository.

### vaccine

```bash
cd vaccine
make
./vaccine "http://localhost/page.php?id=1"
```

The program prints `Hello, world!`, `Passed args check` and the list of its arguments.

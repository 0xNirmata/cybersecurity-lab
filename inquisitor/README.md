# inquisitor

English | [Français](README.fr.md)

A C program that places itself between two hosts of a local network by ARP poisoning and prints the names of the files they transfer over FTP.

## Context

This is a project from the 42 cybersecurity piscine. Run it only on a network you own or are allowed to test.

## How it works

The program takes the IPv4 and MAC addresses of two hosts. It uses the first network interface with an IPv4 address that is not the loopback.

1. **ARP poisoning.** Every second it sends a forged ARP reply to each host through a raw `AF_PACKET` socket. Each reply binds the IP address of the other host to the MAC address of the attacking machine.
2. **Sniffing.** A second thread captures `tcp port 21` with libpcap. It skips the Ethernet, IP and TCP headers, splits the payload into lines and prints the `STOR` and `RETR` commands. With `-v` it prints every non-empty line of the FTP control channel.
3. **Restore.** On Ctrl+C it sends each host five ARP replies with the real MAC address of the other one, then exits.

The program does not forward packets itself. IP forwarding must be enabled in the kernel of the attacking machine; the Docker lab sets it.

## Dependencies

- Linux
- A C compiler available as `cc`
- `make`
- libpcap with its headers (`libpcap-dev` on Debian)
- POSIX threads
- Root privileges to run the program
- Docker with Compose, for the lab

## Build and usage

```sh
make
sudo ./inquisitor <IP-src> <MAC-src> <IP-target> <MAC-target> [-v]
```

`-v` must be the last argument. `make fclean` removes the build output and the executable.

The Docker lab starts an FTP server (`192.168.0.2`), a client (`192.168.0.3`) and an attacker container on one bridge network:

```sh
make up      # start the lab and build inquisitor in the attacker container
make run     # first terminal: run inquisitor between the server and the client
make test    # second terminal: upload one file and download another from the client
make down    # stop the lab
```

`make run` prints `[FTP] STOR upload_test.txt` and `[FTP] RETR hello.txt` when `make test` runs. The client container installs `lftp` when it starts, so `make test` needs that step to be finished.

## To do

- `src/signals.c:16`: only SIGINT restores the ARP tables. After a `kill`, the targets stay poisoned.
- `src/parsing.c:148-182`: the first network interface found is used, which can be the wrong one on a machine with several networks.

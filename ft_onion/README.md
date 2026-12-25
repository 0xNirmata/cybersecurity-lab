# ft_onion

English | [Français](README.fr.md)

A static web page and an SSH server, published as a Tor v3 onion service from one Docker container.

## Context

This is a project from the 42 cybersecurity piscine.

## How it works

The image is based on Debian bookworm, and its entry script starts three daemons:

- Nginx serves the page on `127.0.0.1:80` inside the container.
- OpenSSH listens on port 4242. It accepts public key authentication only, for the user `ghost`, and refuses root logins.
- Tor runs as `debian-tor` and forwards ports 80 and 4242 of the onion address to these two servers.

The Compose file publishes no port on the host. Nginx is bound to the loopback address, while SSH listens on all interfaces of the container, so it also answers on the Docker network. The onion service keys are kept in the `onion_keys` volume, so the address stays the same until that volume is removed.

## Dependencies

- Docker with Docker Compose
- `make`
- Tor Browser, or `tor`, `torsocks`, `curl` and an SSH client

## Build and usage

SSH access uses the key pair matching `srcs/id_ed25519.pub`. To use your own, generate one before building; this replaces the public key, and Git ignores the private key.

```bash
ssh-keygen -t ed25519 -f srcs/id_ed25519
```

```bash
make          # build, start in the background, print the onion address
make onion    # print the address again
make status   # list the listening sockets in the container
make logs     # follow the output of the container
```

`make` hides the output of Docker Compose; run `docker compose up --build` to see it. If `make` prints `not ready yet` instead of the address, run `make onion` a few seconds later. Open the address in Tor Browser, or connect from a terminal:

```bash
ONION=your-address.onion
torsocks curl "http://$ONION"
torsocks ssh -i srcs/id_ed25519 -p 4242 "ghost@$ONION"
```

```bash
make down     # stop the container, keep the address
make clean    # also remove the volume: the next start gets a new address
make fclean   # also remove the image
make re       # fclean, then build and start again
```

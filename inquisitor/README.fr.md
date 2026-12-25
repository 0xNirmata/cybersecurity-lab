# inquisitor

[English](README.md) | Français

Un programme en C qui se place entre deux hôtes d'un réseau local par empoisonnement ARP et affiche les noms des fichiers qu'ils transfèrent en FTP.

## Contexte

C'est un projet de la piscine cybersécurité de 42. Ne le lancez que sur un réseau qui vous appartient ou que vous êtes autorisé à tester.

## Fonctionnement

Le programme reçoit les adresses IPv4 et MAC de deux hôtes. Il utilise la première interface réseau qui a une adresse IPv4 et qui n'est pas la boucle locale.

1. **Empoisonnement ARP.** Chaque seconde, il envoie à chacun des deux hôtes une réponse ARP forgée via une socket brute `AF_PACKET`. Chaque réponse associe l'adresse IP de l'autre hôte à l'adresse MAC de la machine attaquante.
2. **Écoute.** Un second thread capture `tcp port 21` avec libpcap. Il saute les en-têtes Ethernet, IP et TCP, découpe les données en lignes et affiche les commandes `STOR` et `RETR`. Avec `-v`, il affiche toutes les lignes non vides du canal de contrôle FTP.
3. **Restauration.** À la réception de Ctrl+C, il envoie à chaque hôte cinq réponses ARP avec la vraie adresse MAC de l'autre, puis se termine.

Le programme ne relaie pas les paquets lui-même. Le routage IP (IP forwarding) doit être activé dans le noyau de la machine attaquante ; le laboratoire Docker l'active.

## Dépendances

- Linux
- Un compilateur C disponible sous le nom `cc`
- `make`
- libpcap avec ses en-têtes (`libpcap-dev` sous Debian)
- Les threads POSIX
- Les droits root pour lancer le programme
- Docker avec Compose, pour le laboratoire

## Compilation et utilisation

```sh
make
sudo ./inquisitor <IP-src> <MAC-src> <IP-target> <MAC-target> [-v]
```

`-v` doit être le dernier argument. `make fclean` supprime les fichiers compilés et l'exécutable.

Le laboratoire Docker démarre un serveur FTP (`192.168.0.2`), un client (`192.168.0.3`) et un conteneur attaquant sur un même réseau bridge :

```sh
make up      # démarre le laboratoire et compile inquisitor dans le conteneur attaquant
make run     # premier terminal : lance inquisitor entre le serveur et le client
make test    # second terminal : envoie un fichier et en télécharge un autre depuis le client
make down    # arrête le laboratoire
```

`make run` affiche `[FTP] STOR upload_test.txt` et `[FTP] RETR hello.txt` quand `make test` s'exécute. Le conteneur client installe `lftp` à son démarrage : `make test` a besoin que cette étape soit terminée.

## À faire

- `src/signals.c:16` : seul SIGINT restaure les tables ARP. Après un `kill`, les cibles restent empoisonnées.
- `src/parsing.c:148-182` : la première interface réseau trouvée est utilisée, ce qui peut être la mauvaise sur une machine reliée à plusieurs réseaux.

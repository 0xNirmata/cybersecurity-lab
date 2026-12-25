# ft_onion

[English](README.md) | Français

Une page web statique et un serveur SSH, publiés comme service onion Tor v3 depuis un seul conteneur Docker.

## Contexte

C'est un projet de la piscine cybersécurité de 42.

## Fonctionnement

L'image est basée sur Debian bookworm, et son script d'entrée lance trois démons :

- Nginx sert la page sur `127.0.0.1:80` à l'intérieur du conteneur.
- OpenSSH écoute sur le port 4242. Il n'accepte que l'authentification par clé publique, pour l'utilisateur `ghost`, et refuse les connexions de root.
- Tor s'exécute sous `debian-tor` et redirige les ports 80 et 4242 de l'adresse onion vers ces deux serveurs.

Le fichier Compose ne publie aucun port sur l'hôte. Nginx est lié à l'adresse de bouclage, tandis que SSH écoute sur toutes les interfaces du conteneur, et répond donc aussi sur le réseau Docker. Les clés du service onion sont conservées dans le volume `onion_keys` : l'adresse reste la même tant que ce volume n'est pas supprimé.

## Dépendances

- Docker avec Docker Compose
- `make`
- Tor Browser, ou `tor`, `torsocks`, `curl` et un client SSH

## Compilation et utilisation

L'accès SSH utilise la paire de clés correspondant à `srcs/id_ed25519.pub`. Pour utiliser la vôtre, générez-en une avant la construction ; cela remplace la clé publique, et Git ignore la clé privée.

```bash
ssh-keygen -t ed25519 -f srcs/id_ed25519
```

```bash
make          # construit, démarre en arrière-plan, affiche l'adresse onion
make onion    # affiche à nouveau l'adresse
make status   # liste les sockets en écoute dans le conteneur
make logs     # suit la sortie du conteneur
```

`make` masque la sortie de Docker Compose ; lancez `docker compose up --build` pour la voir. Si `make` affiche `not ready yet` à la place de l'adresse, lancez `make onion` quelques secondes plus tard. Ouvrez l'adresse dans Tor Browser, ou connectez-vous depuis un terminal :

```bash
ONION=your-address.onion
torsocks curl "http://$ONION"
torsocks ssh -i srcs/id_ed25519 -p 4242 "ghost@$ONION"
```

```bash
make down     # arrête le conteneur, conserve l'adresse
make clean    # supprime aussi le volume : le prochain démarrage donne une nouvelle adresse
make fclean   # supprime aussi l'image
make re       # fclean, puis reconstruit et redémarre
```

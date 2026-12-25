# cybersecurity-lab

[English](README.md) | Français

Sept exercices de cybersécurité en Python, C, C++, Rust et Docker : collecte sur le web, mots de passe à usage unique, chiffrement de fichiers, empoisonnement ARP, rétro-ingénierie, service caché Tor et injection SQL.

## Contexte

Ce sont des projets de la piscine cybersécurité de 42. Chaque répertoire est indépendant.

## Fonctionnement

**`arachnida`** (Python). `spider.py` parcourt un site en profondeur, reste sur le domaine de départ et ignore les URL déjà visitées. Il enregistre les images `jpg`, `jpeg`, `png`, `gif` et `bmp` qu'il trouve. Les images ne sont téléchargées qu'avec `-r` ; sans cette option le programme se termine sans rien récupérer. `scorpion.py` affiche la taille, les dates et les balises EXIF de fichiers image.

**`ft_otp`** (C). `-g` vérifie une clé hexadécimale d'au moins 64 caractères et l'écrit dans `ft_otp.key`, chiffrée en AES-256-CBC. `-k` déchiffre ce fichier et calcule un TOTP à 6 chiffres : HMAC-SHA1 du nombre de périodes de 30 secondes écoulées depuis 1970, puis troncature dynamique. La clé AES est censée être une empreinte d'une chaîne compilée dans le programme, mais `EVP_Digest` est appelé sans algorithme d'empreinte. Le tampon de la clé reste non initialisé, et `-k` peut échouer avec `decryption failed`.

**`stockholm`** (C++). Il parcourt `$HOME/infection` récursivement et chiffre les fichiers dont l'extension figure dans la liste de `extensions.hpp`. Chaque fichier est chiffré en AES-256-CBC avec un IV aléatoire, écrit dans un fichier temporaire, renommé avec le suffixe `.ft`, puis l'original est supprimé. `--reverse` fait l'inverse. La clé passée en argument doit compter au moins 16 caractères, mais la clé AES est le SHA-256 d'une chaîne compilée dans le programme.

**`inquisitor`** (C). Il envoie chaque seconde de fausses réponses ARP à deux machines, pour que leur trafic passe par la machine attaquante. Un second thread capture le port TCP 21 avec libpcap et affiche les commandes FTP `STOR` et `RETR`, ou toutes les lignes non vides avec `-v`. Sur Ctrl-C, il renvoie les vraies associations d'adresses aux deux machines.

**`rev`** (C). Trois binaires qui demandent une clé, à analyser par rétro-ingénierie. `easy` et `medium` contiennent la clé et une réécriture en C de la vérification ; `hard` ne contient que le binaire.

**`ft_onion`** (Docker). Un conteneur exécute Nginx, un serveur SSH sur le port 4242 et Tor. Tor publie les deux comme service onion et aucun port n'est publié sur la machine hôte. SSH n'accepte qu'une clé publique, pour l'utilisateur `ghost`.

**`vaccine`** (ébauche en Rust, à réécrire en C ou en C++). Un scanner d'injection SQL inachevé. Le programme affiche ses arguments et n'envoie aucune requête. Voir [vaccine/README.fr.md](vaccine/README.fr.md).

## Dépendances

- `make`, un compilateur C (`cc`, `gcc`) et un compilateur C++17 (`c++`)
- Les fichiers de développement d'OpenSSL (`ft_otp`, `stockholm`)
- Les fichiers de développement de libpcap (`inquisitor`)
- Python 3 (`arachnida`, `stockholm/test.py`), avec `requests`, `beautifulsoup4` et `Pillow` pour `arachnida`
- La bibliothèque C 32 bits (`rev` : `level1`, `level2`)
- Docker avec Compose (`ft_onion`, labo `inquisitor`)
- Tor Browser, ou `tor` avec `torsocks` (pour joindre `ft_onion`)
- Rust avec `cargo` (`vaccine`)

## Compilation et utilisation

Chaque bloc part de la racine du dépôt.

### arachnida

```bash
python3 arachnida/ex00/spider.py -r -l 2 -p ./data https://example.com
python3 arachnida/ex01/scorpion.py photo.jpg
```

La première commande lit la page de départ et les pages qu'elle référence sur le même hôte, et enregistre leurs images dans `./data`. La seconde affiche les métadonnées d'une image.

### ft_otp

```bash
cd ft_otp
make
printf '3132333435363738393031323334353637383930313233343536373839303132\n' > key.hex
./ft_otp -g key.hex
./ft_otp -k ft_otp.key
```

`-g` crée `ft_otp.key` dans le répertoire courant, `-k` le lit.

### stockholm

Le programme réécrit les fichiers de `$HOME/infection`. Ne le lancez que sur des copies, dans une machine ou un compte jetable.

```bash
cd stockholm
make
python3 test.py
./stockholm 0123456789abcdef
./stockholm --reverse 0123456789abcdef
```

`test.py` crée `$HOME/infection` avec des fichiers d'exemple s'il n'existe pas. La première exécution de `./stockholm` chiffre, la seconde déchiffre. `--silent` supprime l'affichage des noms de fichiers.

### inquisitor

`make` compile le binaire. Ne le lancez que sur un réseau qui vous appartient ou que vous êtes autorisé à tester. Son exécution demande les droits root et prend deux couples IPv4 et MAC : `./inquisitor <IP-src> <MAC-src> <IP-target> <MAC-target> [-v]`. Le labo Docker contient un serveur FTP, un client et un attaquant :

```bash
cd inquisitor
make up
make run
```

Dans un second terminal, `make test` lance un envoi et un téléchargement FTP depuis le client, et `make down` arrête le labo.

### rev

```bash
cd rev/easy
./level1 < password
gcc source.c -o /tmp/level1
/tmp/level1 < password
```

Les deux programmes affichent `Good job.` `rev/medium` s'utilise de la même façon avec `level2`. `level1` et `level2` sont en 32 bits.

### ft_onion

```bash
cd ft_onion
make
```

`make` construit et démarre le conteneur, puis affiche l'adresse onion. `make onion` l'affiche à nouveau et `make down` arrête le conteneur. SSH demande la clé privée qui correspond à `srcs/id_ed25519.pub`, absente du dépôt.

### vaccine

```bash
cd vaccine
make
./vaccine "http://localhost/page.php?id=1"
```

Le programme affiche `Hello, world!`, `Passed args check` et la liste de ses arguments.

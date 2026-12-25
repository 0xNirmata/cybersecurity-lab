# ft_otp

[English](README.md) | Français

Un programme en C qui conserve une clé hexadécimale dans un fichier chiffré et en calcule un mot de passe à usage unique basé sur le temps (TOTP) à 6 chiffres.

## Contexte

C'est un projet de la piscine cybersécurité de 42.

## Fonctionnement

`-g` lit le fichier de clé et vérifie qu'il contient au moins 64 caractères hexadécimaux, en nombre pair. Il chiffre ce texte avec AES-256-CBC (OpenSSL EVP) et un IV aléatoire de 16 octets. Il écrit l'IV suivi du texte chiffré dans `ft_otp.key`, dans le répertoire courant.

`-k` déchiffre un tel fichier et calcule le code, selon les RFC 4226 et RFC 6238 :

1. Décoder le texte hexadécimal en octets.
2. Diviser l'heure Unix par 30 et écrire le résultat sur 8 octets en gros-boutiste.
3. Calculer le HMAC-SHA1 de ces octets avec la clé.
4. Appliquer la troncature dynamique et afficher le résultat modulo 1000000, sur 6 chiffres.

La clé AES est censée être l'empreinte d'une chaîne compilée dans le programme, mais `EVP_Digest` est appelé sans algorithme de hachage. Le tampon de la clé reste non initialisé, et `-k` peut échouer avec `decryption failed`.

## Dépendances

- Un compilateur C et `make`
- Les fichiers de développement d'OpenSSL (`libcrypto`)
- La commande `openssl`, pour créer la clé d'exemple
- `oathtool`, facultatif, pour calculer un code de référence

## Compilation et utilisation

```bash
make
openssl rand -hex 32 > key.hex
./ft_otp -g key.hex
./ft_otp -k ft_otp.key
oathtool --totp "$(cat key.hex)"
```

La deuxième commande crée une clé aléatoire de 32 octets écrite sous la forme de 64 caractères hexadécimaux. `-g` l'enregistre chiffrée dans `ft_otp.key`, et `-k` affiche le code du moment quand le déchiffrement réussit. `oathtool` calcule un code à partir de la même clé, pour comparaison.

`make debug` recompile avec AddressSanitizer et UndefinedBehaviorSanitizer. `make fclean` supprime le répertoire `build/` et le binaire.

## À faire

- `src/storage.c:22-23` : `EVP_Digest` est appelée avec un algorithme `NULL`, donc la clé AES n'est jamais calculée et `-k` ne peut pas déchiffrer la clé stockée. Elle devrait recevoir SHA-256.

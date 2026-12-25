# stockholm

[English](README.md) | Français

Un programme C++ qui chiffre et déchiffre les fichiers de `$HOME/infection`, sur le modèle de l'étape de chiffrement du rançongiciel WannaCry.

## Contexte

C'est un projet de la piscine cybersécurité de 42. Le programme réécrit les fichiers et supprime les originaux : ne le lancez que sur des copies, sur une machine ou un compte jetable.

## Fonctionnement

Le programme parcourt `$HOME/infection` et ses sous-répertoires. Il retient les fichiers ordinaires dont l'extension figure dans la liste WannaCry de `include/extensions.hpp` ; la comparaison respecte la casse.

Chaque fichier est chiffré en AES-256-CBC avec OpenSSL, avec un IV aléatoire de 16 octets. L'IV et le texte chiffré sont écrits dans un fichier temporaire, renommé avec le nom d'origine suivi de `.ft`. L'original est ensuite supprimé.

Avec `--reverse`, le programme prend les fichiers `.ft`, lit l'IV dans les 16 premiers octets, déchiffre et rétablit le nom d'origine.

La clé AES est le SHA-256 d'une chaîne compilée dans le programme. De l'argument clé, seule la longueur est vérifiée (16 caractères ou plus) ; il ne change donc rien au chiffrement : n'importe quel argument de cette longueur déchiffre les fichiers.

## Dépendances

- Compilateur C++17
- `make`
- Fichiers de développement d'OpenSSL
- Python 3 (pour `test.py`, qui crée un dossier d'exemple)

## Compilation et utilisation

```bash
make
python3 test.py
./stockholm 0123456789abcdef
./stockholm --reverse 0123456789abcdef
```

`python3 test.py` remplit `$HOME/infection` avec des fichiers d'exemple ; il ne change rien si le dossier existe déjà. La première commande `./stockholm` chiffre les fichiers visés, la seconde les restaure.

| Option                        | Effet                                                  |
| ----------------------------- | ------------------------------------------------------ |
| `-r <clé>`, `--reverse <clé>` | Déchiffrer ; la clé doit suivre immédiatement l'option |
| `-s`, `--silent`              | Ne pas afficher les noms de fichiers                   |
| `-h`, `--help`                | Afficher la ligne d'usage                              |
| `-v`, `--version`             | Afficher la version                                    |

`python3 test.py --clean` supprime `$HOME/infection` et tout son contenu. `make fclean` supprime les fichiers objets et le binaire.

## À faire

- `src/Cipher.cpp:33`, `:139` : la clé donnée en ligne de commande est ignorée. Les lignes 50 et 150 utilisent un mot de passe fixe, donc n'importe quelle clé de 16 caractères ou plus déchiffre les fichiers.
- `src/Cipher.cpp:121-135` : l'écriture n'est pas vérifiée avant la suppression du fichier d'origine.

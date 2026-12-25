# rev

[English](README.md) | Français

Un exercice de rétro-ingénierie en trois niveaux : des binaires Linux qui demandent une clé, à retrouver en les analysant.

## Contexte

C'est un projet de la piscine cybersécurité de 42.

## Fonctionnement

Chaque niveau est un exécutable ELF. Il demande une clé, puis affiche `Good job.` ou `Nope.`

Le travail d'un niveau consiste à analyser le binaire, à trouver une clé qu'il accepte et à réécrire sa vérification en C. Il y a un répertoire par niveau :

| Répertoire | Binaire  | Format         | Résultats de l'analyse |
| ---------- | -------- | -------------- | ---------------------- |
| `easy`     | `level1` | x86 32 bits    | `source.c`, `password` |
| `medium`   | `level2` | x86 32 bits    | `source.c`, `password` |
| `hard`     | `level3` | x86-64 64 bits | aucun, le binaire seul |

`source.c` est la vérification écrite en C et `password` contient la clé.

## Dépendances

- Linux sur x86-64
- Bibliothèque C 32 bits (`level1`, `level2`)
- `gcc` (pour compiler `source.c`)

## Compilation et utilisation

Les binaires sont fournis déjà compilés. Depuis la racine du dépôt, ces commandes lancent le premier niveau, qui attend une clé :

```bash
cd rev/easy
./level1
```

`rev/medium/level2` et `rev/hard/level3` se lancent de la même façon.

Pour compiler la version C d'un niveau, pour `easy` ou `medium` :

```bash
cd rev/easy
gcc source.c -o /tmp/level1
/tmp/level1
```

Le programme compilé demande une clé de la même façon.

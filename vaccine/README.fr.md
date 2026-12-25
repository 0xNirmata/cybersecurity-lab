# vaccine

[English](README.md) | Français

Un scanner d'injection SQL inachevé. L'ébauche actuelle est en Rust et affiche les arguments de sa ligne de commande.

## Contexte

C'est un projet de la piscine cybersécurité de 42. Il sera réécrit en C ou en C++ ; le langage n'est pas encore choisi.

## Fonctionnement

Le code est une bibliothèque (`src/lib.rs`) accompagnée d'un petit binaire (`src/main.rs`). Le binaire affiche `Hello, world!`, `Passed args check` et la liste de ses arguments. Il n'envoie aucune requête.

La bibliothèque contient un analyseur d'arguments dans `src/cli/parse.rs`, que le binaire n'appelle pas. Il lit `-X GET` ou `-X POST` (GET par défaut), `-o <fichier>`, `-h` et une URL, et renvoie une `Config` ou une erreur d'usage. `src/error.rs` définit le type d'erreur.

Les autres modules (`url`, `http`, `scanner`, `techniques`, `engine`, `extract`, `report`) déclarent leurs sous-modules, et les fichiers de ces sous-modules sont vides. Les fichiers de test dans `tests/` sont vides aussi.

## Dépendances

- Rust avec `cargo`, édition 2024
- `make`

## Compilation et utilisation

```bash
make
./vaccine -X POST -o results.txt "http://localhost/page.php?id=1"
```

`make` compile un binaire en mode release avec `cargo` et le copie dans `./vaccine`. La seconde commande affiche les arguments reçus ; elle ne crée pas `results.txt`.

`make debug` recompile sans optimisation et `make fclean` supprime les fichiers compilés et le binaire.

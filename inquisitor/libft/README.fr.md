# libft

[English](README.md) | Français

Une bibliothèque C statique (`libft.a`) : fonctions de type libc, tableaux de chaînes, listes chaînées, `ft_printf` et `get_next_line`.

## Contexte

C'est la libft du cursus 42. La copie de ce répertoire est compilée et liée par `inquisitor`.

## Fonctionnement

`include/libft.h` est le seul en-tête public. Le `Makefile` compile tous les fichiers `.c` trouvés sous `src/` et archive les objets dans `libft.a`.

| Répertoire | Contenu                                                                                                   |
| ---------- | --------------------------------------------------------------------------------------------------------- |
| `ctype`    | tests de caractères et conversion de casse                                                                |
| `string`   | recherche, copie, comparaison, découpage, concaténation, rognage, conversion de nombres                   |
| `memory`   | remplissage, copie, recherche, comparaison, `ft_calloc` avec contrôle du débordement de la multiplication |
| `io`       | écriture sur un descripteur de fichier                                                                    |
| `array`    | longueur, copie, ajout et affichage de tableaux `char **` terminés par NULL                               |
| `list`     | liste simplement chaînée (`t_list`)                                                                       |
| `printf`   | `ft_printf` : écrit sur la sortie standard, gère `%c %s %p %d %i %u %x %X %%`, sans drapeaux ni largeur   |
| `gnl`      | `get_next_line` : renvoie la ligne suivante d'un descripteur de fichier                                   |

`get_next_line` lit des blocs de `BUFFER_SIZE` octets (10 par défaut) jusqu'à ce que son tampon contienne un saut de ligne ou que le fichier se termine. Elle renvoie la première ligne et garde le reste pour l'appel suivant. Ce tampon est une seule variable statique, partagée par tous les descripteurs. Pour changer la taille de lecture, lancez `make re CPPFLAGS="-Iinclude -DBUFFER_SIZE=1024"`.

## Dépendances

- Un compilateur C accessible sous le nom `cc`
- `make`, `ar`, `find`

## Compilation et utilisation

Lancez ces commandes dans ce répertoire. Les commandes après `make` compilent et exécutent un programme qui affiche chaque ligne en entrée précédée de sa longueur, saut de ligne compris.

```bash
make
cat > main.c <<'EOF'
#include "libft.h"

int main(void)
{
    char    *line;

    while ((line = get_next_line(0)) != NULL)
    {
        ft_printf("%d %s", (int)ft_strlen(line), line);
        free(line);
    }
    return (0);
}
EOF
cc -Wall -Wextra -Werror -Iinclude main.c -L. -lft -o a.out
printf 'first line\nsecond\n' | ./a.out
```

`make clean` supprime `obj/`, `make fclean` supprime aussi `libft.a`.

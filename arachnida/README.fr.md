# arachnida

[English](README.md) | Français

Deux scripts Python : `spider.py` télécharge les images d'un site web et `scorpion.py` affiche les métadonnées de fichiers image.

## Contexte

C'est un projet de la piscine cybersécurité de 42.

## Fonctionnement

`spider.py` parcourt le site en profondeur à partir de l'URL donnée. Sur chaque page, il télécharge les fichiers désignés par le `src` des balises `<img>`, puis suit les liens `<a>` qui restent sur le même hôte. Les fragments d'URL sont retirés et un ensemble des pages visitées évite de parcourir deux fois la même page.

Une image est conservée quand le chemin de son URL se termine par `.jpg`, `.jpeg`, `.png`, `.gif` ou `.bmp`, quelle que soit la casse, et que le serveur répond avec un type de contenu `image/`. Son nom commence par 8 caractères du MD5 de son URL, ce qui distingue les fichiers de même nom. Elle est écrite dans un fichier temporaire, puis renommée.

`scorpion.py` accepte les mêmes extensions et ignore les autres fichiers sans message. Pour chaque image, il affiche la taille et les dates données par le système de fichiers, puis les balises EXIF de premier niveau lues avec Pillow. Les sous-répertoires Exif et GPS ne sont pas décodés : `ExifOffset` et `GPSInfo` apparaissent sous forme de nombres.

## Dépendances

- Python 3
- `requests`
- `beautifulsoup4`
- `Pillow`

## Compilation et utilisation

Il n'y a rien à compiler. Depuis le répertoire `arachnida` :

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install requests beautifulsoup4 Pillow

python3 ex00/spider.py -r -l 1 https://example.com
python3 ex00/spider.py -r -l 3 -p ./images https://example.com
python3 ex01/scorpion.py photo.jpg logo.png
```

La première commande `spider.py` enregistre les images de la page de départ dans `./data/`. La seconde atteint aussi les pages à deux liens de distance au plus et enregistre dans `./images`. La dernière commande affiche un bloc de métadonnées par image.

| Option    | Effet                                                                                 |
| --------- | ------------------------------------------------------------------------------------- |
| `-r`      | active le parcours ; sans elle, `spider.py` ne télécharge rien                        |
| `-l N`    | nombre de niveaux de pages, page de départ comprise (5 par défaut) ; doit suivre `-r` |
| `-p PATH` | répertoire de sortie (`./data/` par défaut)                                           |

Chaque option s'écrit séparément (`-rl` est refusé) et l'URL se place en dernier.

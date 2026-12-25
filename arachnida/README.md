# arachnida

English | [Français](README.fr.md)

Two Python scripts: `spider.py` downloads the images of a website and `scorpion.py` prints the metadata of image files.

## Context

This is a project from the 42 cybersecurity piscine.

## How it works

`spider.py` crawls depth-first from the given URL. On each page it downloads the files named by the `src` of the `<img>` tags, then follows the `<a>` links that stay on the same host. URL fragments are removed and a visited set prevents crawling the same page twice.

An image is kept when the path of its URL ends in `.jpg`, `.jpeg`, `.png`, `.gif` or `.bmp`, in any letter case, and the server answers with an `image/` content type. Its name starts with 8 characters of the MD5 of its URL, which separates files that share a name. It is written to a temporary file, then renamed.

`scorpion.py` accepts the same extensions and skips other files without a message. For each image it prints the size and dates given by the file system, then the top-level EXIF tags read with Pillow. The Exif and GPS sub-directories are not decoded: `ExifOffset` and `GPSInfo` appear as numbers.

## Dependencies

- Python 3
- `requests`
- `beautifulsoup4`
- `Pillow`

## Build and usage

There is nothing to build. From the `arachnida` directory:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install requests beautifulsoup4 Pillow

python3 ex00/spider.py -r -l 1 https://example.com
python3 ex00/spider.py -r -l 3 -p ./images https://example.com
python3 ex01/scorpion.py photo.jpg logo.png
```

The first `spider.py` command saves the images of the start page in `./data/`. The second also reaches pages at most two links away and saves into `./images`. The last command prints one block of metadata per image.

| Option    | Effect                                                                       |
| --------- | ---------------------------------------------------------------------------- |
| `-r`      | enables the crawl; without it `spider.py` downloads nothing                  |
| `-l N`    | number of page levels, start page included (default 5); must come after `-r` |
| `-p PATH` | output directory (default `./data/`)                                         |

Write each option separately (`-rl` is rejected) and put the URL last.

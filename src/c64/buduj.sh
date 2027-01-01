#!/bin/bash
# Buduje dane, program i wersje spakowana. Wymaga: 64tass, python3 z pillow i numpy.
# Uzycie: ./buduj.sh Barlow-Bold.ttf [WYNIK.prg]
set -e
cd "$(dirname "$0")"
python3 dane.py twarz.png oko.png "$1" .
64tass -C -a -q singularity.asm -o /tmp/raw.prg
python3 pakuj.py /tmp/raw.prg "${2:-../singularity64.prg}"

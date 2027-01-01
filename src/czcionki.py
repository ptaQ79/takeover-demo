#!/usr/bin/env python3
"""Robi litery.dat dla wersji na Linuksa (napisy.inc).

Uzycie: czcionki.py KATALOG_Z_FONTAMI teksty_en.inc litery.dat
Fonty (licencja OFL, Google Fonts): Inconsolata.ttf (zmienny),
Barlow-Bold.ttf, Barlow-Regular.ttf.

Format: 4 fonty x 96 znakow (32..127) x 8 bajtow:
  odstep, x (ze znakiem), y, szerokosc, wysokosc, 0, dw poczatek w strumieniu
potem strumien 4-bitowy: krycie 0..15; po 0 i 15 dlugosc serii:
  n<15 -> n+1, n=15 -> nastepne dwa pola: 16+bajt
"""
import re, struct, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

OS = 8                                  # nadprobkowanie
# plik, os (szer., grubosc), rozmiar em, skala x, linia bazowa od gory komorki,
# staly odstep (0 = z fontu), gamma krycia (<1 pogrubia, jak GDI)
FONTS = [
    ("Inconsolata.ttf", (115, 800), 23.0, 1.0, 21, 14, 0.75),
    ("Barlow-Bold.ttf", None, 67.0, 1.0, 66, 0, 0.9),
    ("Barlow-Regular.ttf", None, 30.0, 1.04, 30, 0, 0.6),
    ("Inconsolata.ttf", (113, 800), 60.0, 1.0, 55, 34, 0.9),
]


def load(d, name, axes, em):
    f = ImageFont.truetype(f"{d}/{name}", round(em * OS), layout_engine=ImageFont.Layout.BASIC)
    if axes:
        order = [a["name"] for a in f.get_variation_axes()]
        f.set_variation_by_axes([axes[0] if b"idth" in n else axes[1] for n in order])
    return f


def chars(src):
    """Ktore znaki potrzebuje kazdy font."""
    t = open(src, encoding="utf-8").read()
    need = [set(), set(), set(), set()]
    for m in re.finditer(r"^\s*TXT (.*?),'(.*)'\s*$", t, re.M):
        need[int(m[1].split(",")[4])] |= set(m[2])
    for m in re.finditer(r"^(?:scrollTxt|\s+) ?du '(.*)'", t, re.M):
        need[3] |= set(m[1])
    return need


def rle(a, out):
    a = a.flatten().tolist()
    i = 0
    while i < len(a):
        v = a[i]
        out.append(v)
        i += 1
        if v in (0, 15):
            n = 1
            while i < len(a) and a[i] == v and n < 271:
                n += 1
                i += 1
            if n < 16:
                out.append(n - 1)
            else:
                out += [15, (n - 16) >> 4, (n - 16) & 15]


def main():
    d, src, dst = sys.argv[1:4]
    need = chars(src)
    table, stream = bytearray(), bytearray()
    for (name, axes, em, sx, base, fix, gamma), use in zip(FONTS, need):
        f = load(d, name, axes, em)
        for c in map(chr, range(32, 128)):
            if c not in use:
                table += bytes(8)
                continue
            adv = fix or round(f.getlength(c) / OS * sx)
            pad = 8 * OS
            w, h = int(f.getlength(c)) + 2 * pad, int(em * 1.6) * OS
            im = Image.new("L", (w, h))
            ImageDraw.Draw(im).text((pad, base * OS), c, fill=255, font=f, anchor="ls")
            # kolumny po skalowaniu sx, potem srednia z blokow OS x OS
            nw = round(w * sx / OS + 0.5) * OS
            im = im.transform((nw, h), Image.Transform.AFFINE, (1 / sx, 0, pad - pad / sx, 0, 1, 0), Image.Resampling.BILINEAR)
            a = np.asarray(im, float).reshape(h // OS, OS, nw // OS, OS).mean((1, 3)) / 255
            q = np.rint(a ** gamma * 15).astype(int)
            ys, xs = np.nonzero(q)
            if not len(ys):
                table += struct.pack("<BbBBBBH", adv, 0, 0, 0, 0, 0, 0)
                continue
            y0, y1, x0, x1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
            table += struct.pack("<BbBBBBH", adv, x0 - 8, y0, x1 - x0, y1 - y0, 0, len(stream))
            n = []
            rle(q[y0:y1, x0:x1], n)
            if len(n) & 1:
                n.append(0)
            stream += bytes(a << 4 | b for a, b in zip(n[::2], n[1::2]))
    open(dst, "wb").write(table + stream)
    print(dst, len(table), "+", len(stream), "bajtow")


if __name__ == "__main__":
    main()

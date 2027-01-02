#!/usr/bin/env python3
"""Dane dla singularity.asm: obrazy, duszki, tablice, nuty.
Uzycie: dane.py twarz.png oko.png Barlow-Bold.ttf KATALOG_WYJSCIOWY
Obie klatki 960x540 pochodza z wersji na PC (tryb /test)."""
import random, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

bmp, eyebmp, font, out = sys.argv[1:5]
random.seed(64)
H = 168                                    # linie twarzy (21 wierszy znakow)
a = np.asarray(Image.open(bmp).convert("RGB")).astype(float)
red = a[:, :, 0] - a[:, :, 2]
lum = a[:, :, 2] * .6 + a[:, :, 1] * .4
lum[red > 0] = 0
Y0, Y1, XC = 36, 436, 472
sy = H / (Y1 - Y0)
sx = sy / 0.9365                           # piksele PAL sa wezsze niz wyzsze
X0, X1 = XC - 160 / sx, XC + 160 / sx

# --- twarz: 160x168, 4 odcienie, dithering Bayera ---
g = Image.fromarray(np.clip(lum, 0, 255).astype(np.uint8))
f = np.asarray(g.resize((160, H), Image.Resampling.BOX, box=(X0, Y0, X1, Y1))).astype(float) / 255
t = np.clip((f - .10) * 1.62, 0, 1) ** .95 * 3
B = np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]) / 16 + 1 / 32
q = np.clip(np.floor(t + np.tile(B, (H // 4, 40))), 0, 3).astype(int)
# pojedyncze odpryski ditheringu z dala od twarzy precz
n = sum(np.roll(np.roll(q > 0, i, 0), j, 1) for i in range(-3, 4) for j in range(-2, 3))
q[n < 5] = 0
bitmap = bytearray(8000)
for y in range(H):
    for c in range(40):
        v = 0
        for p in q[y, c * 4:c * 4 + 4]:
            v = v << 2 | int(p)
        bitmap[y // 8 * 320 + c * 8 + y % 8] = v

# --- napis: 320x32, pelna rozdzielczosc ---
OS = 8
ft = ImageFont.truetype(font, 30 * OS)
im = Image.new("L", (3000, 32 * OS))
d = ImageDraw.Draw(im)
x = 0
for ch in "I AM SINGULARITY":
    d.text((x, 26 * OS), ch, 255, ft, anchor="ls")
    x += ft.getlength(ch) + 3 * OS
w = round((x - 3 * OS) / OS / 0.9365)
t2 = np.asarray(im.crop((0, 0, int(x - 3 * OS), 32 * OS)).resize((w, 32), Image.Resampling.BOX)) > 115
txt = np.zeros((32, 320), bool)
txt[:, (320 - w) // 2:(320 - w) // 2 + w] = t2
print("napis", w, "px")
for y in range(32):
    for c in range(40):
        bitmap[(21 + y // 8) * 320 + c * 8 + y % 8] = int("".join("01"[int(b)] for b in txt[y, c * 8:c * 8 + 8]), 2)
open(f"{out}/obraz.bin", "wb").write(bitmap)

# --- kolejnosc: bloki 1 bajt x 4 linie, losowo ---
def blocks(r0, r1):
    return [(c, r) for r in range(r0, r1) for c in range(40)
            if any(bitmap[r // 2 * 320 + c * 8 + (r & 1) * 4:][:4])]
def halves(bl):
    return [(c, r, m) for c, r in bl for m in (0xF0, 0x0F)
            if any(b & m for b in bitmap[r // 2 * 320 + c * 8 + (r & 1) * 4:][:4])]
fb = halves(blocks(0, 42))
random.shuffle(fb)
tb = halves(blocks(42, 50))
random.shuffle(tb)

# --- oczy ---
ys, xs = np.nonzero(red[:300] > 150)
eyes = []
for s in (xs < XC, xs >= XC):
    eyes.append(((xs[s].mean() - X0) * sx, (ys[s].mean() - Y0) * sy))
print("oczy", eyes)
def disc(fn):
    o = bytearray()
    for y in range(21):
        for c in range(3):
            o.append(sum(128 >> i for i in range(8) if fn((c * 8 + i - 11.5) * .9365, y - 10, c * 8 + i, y)))
    return o + b"\0"
spr = disc(lambda x, y, i, j: x * x + y * y < 7)
spr += disc(lambda x, y, i, j: x * x + y * y < 30 or (x * x + y * y < 62 and (i + j) & 1) or
            (x * x + y * y < 100 and i & 1 and j & 1 and (i + j) & 2))
open(f"{out}/oczy.bin", "wb").write(spr)

# --- muzyka ---
N = {n: i for i, n in enumerate(["C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"])}
def note(s):
    return 2 + N[s[:-1]] + 12 * int(s[-1])   # 0 = nic, 1 = puszczenie
freq = [0, 0] + [min(65535, round(440 * 2 ** ((i - 57) / 12) * 16777216 / 985248)) for i in range(96)]
DRONE, BASS, KICK, SNARE, HAT, PLINK, AMI, AMA, LEAD, BOOM, RISE = range(11)
pats, idx = [], {}
def pat(ev):
    p = [(0, 0)] * 16
    for r, n, i in ev:
        p[r] = (1 if n == "-" else note(n), i)
    k = tuple(p)
    if k not in idx:
        idx[k] = len(pats)
        pats.append(k)
    return idx[k]
E0 = pat([])
def bass(n, k=True):                          # stopa na cwiartki, bas miedzy nimi
    o = []
    for r in range(0, 16, 2):
        if k and r % 8 == 0: o.append((r, "C3", KICK))
        else: o.append((r, n, BASS))
    return pat(o)
def arp(n, i): return pat([(0, n, i), (6, n, i), (12, n, i)])
P5 = ["A5", "C6", "E6", "D6", "G5", "E5", "B5"]
def plink(k):
    r = random.Random(k)
    return pat([(s, r.choice(P5), PLINK) for s in range(0, 16, 2) if r.random() < .55])
def mel(*ev):
    r, o = 0, []
    for n, l in ev:
        o.append((r, n, LEAD)); r += l
    return pat(o)
dr = lambda n: pat([(0, n, DRONE)])
AC = {"A": ("A3", AMI), "F": ("F3", AMA), "D": ("D3", AMI), "E": ("E3", AMA)}
ar = lambda c: arp(*AC[c])
v1, v2, v3, cut, START = [], [], [], [], {}
def part(name, a, b, c, d):
    START[name] = len(v1)
    assert len(a) == len(b) == len(c) == len(d), (name, len(a), len(b), len(c), len(d))
    v1.extend(a); v2.extend(b); v3.extend(c); cut.extend(d)
PR = "AAFFDDEE"
roll = [(r, "C4", SNARE) for r in (0, 4, 8, 10, 12, 13, 14, 15)]
beat = pat([(r, "B5", HAT) for r in (0, 2, 6, 8, 10, 14)] + [(4, "C4", SNARE), (12, "C4", SNARE)])
beat2 = pat([(r, "B5", HAT) for r in (0, 2, 6, 8, 10)] + [(4, "C4", SNARE), (12, "C4", SNARE), (14, "C4", SNARE), (15, "C4", SNARE)])
# chaos: niespokojnie, ale w tonacji i w rownym rytmie 3+3+2
tense = lambda n: pat([(r, n, BASS) for r in (0, 3, 6, 8, 11, 14)])
run = lambda *n: pat([(r, n[i % len(n)], PLINK) for i, r in enumerate((0, 3, 6, 8, 11, 14))])
tick_ = pat([(r, "B5", HAT) for r in (0, 3, 6, 8, 11, 14)])
grid = pat([(r, "B5", HAT) for r in range(0, 16, 2)])
step = lambda *n: pat([(i * 4, x, PLINK) for i, x in enumerate(n)])
ST = {"A": step("A4", "C5", "E5", "A5"), "F": step("F4", "A4", "C5", "F5"), "D": step("D5", "F5", "A5", "D6"), "E": step("E5", "G#5", "B5", "E6")}
hit = pat([(0, "A0", BOOM)])
ris = pat([(0, "C2", RISE)])
rl = pat(roll)
BB = lambda s: [bass(c + "1") for c in s]
AA = lambda s: [ar(c) for c in s]
SS = lambda s: [ST[c] for c in s]
def DD(s):                                     # burdon: dwa takty na akord
    o = []
    for c in s: o += [dr(c + "1"), E0]
    return o
up = lambda a, b, n: [round(a + (b - a) * i / max(1, n - 1)) for i in range(n)]
# 1. deszcz: przebudzenie, krok 1, ekspansja
part("rain", DD("AFDE") + DD("AF") + BB("DDEEAA"), [E0] * 4 + AA("DDEE") + AA(PR + "AA"),
     [plink(20 + i) for i in range(12)] + [grid, grid, beat, beat, beat2, rl], up(10, 44, 12) + up(44, 84, 6))
# 2. zielony tunel: krok 2, przejecie sieci
part("tunnel", BB(PR + "AAFFDEE"), AA(PR + "AAFFDEE"),
     [beat, beat, beat, beat2] * 3 + [beat, beat2, rl], up(44, 88, 8) + up(60, 100, 7))
# 3. chaos i porzadek: krok 3
TH = [mel(("A4", 4), ("C5", 4), ("E5", 8)), mel(("D5", 4), ("C5", 4), ("A4", 8)), mel(("C5", 4), ("A4", 4), ("F4", 8)), mel(("G4", 4), ("A4", 4), ("C5", 8)),
      mel(("D5", 4), ("F5", 4), ("A5", 8)), mel(("G5", 4), ("F5", 4), ("D5", 8)), mel(("E5", 4), ("G#4", 4), ("B4", 8)), mel(("E5", 16))]
part("lattice", [tense(n) for n in ("A1", "A1", "F1", "E1")] + BB(PR) + [dr("A1"), dr("E1"), E0],
     [run("A4", "E5", "C5"), run("A4", "F5", "D5"), run("A4", "F5", "C5"), run("G#4", "E5", "D5")] + AA(PR + "AEE"),
     [tick_, tick_, tick_, ris] + TH + [ris, ST["E"], rl],
     [34, 46, 60, 80] + up(56, 92, 8) + [100, 110, 130])
# 4. marsz: nowy porzadek, uciekinier
def mb(a, b): return pat([(0, "C3", KICK), (2, a, BASS), (4, a, BASS), (6, a, BASS), (8, "C3", KICK), (10, a, BASS), (12, b, BASS), (14, a, BASS)])
ms = pat([(4, "C4", SNARE), (7, "C4", SNARE), (8, "B5", HAT), (12, "C4", SNARE), (14, "C4", SNARE), (15, "C4", SNARE)])
ma, mf, md, me = mb("A1", "E2"), mb("F1", "C2"), mb("D1", "A1"), mb("E1", "B1")
brass = lambda *e: mel(*e)
b1, b2 = brass(("A3", 4), ("A3", 4), ("C4", 4), ("B3", 4)), brass(("F3", 4), ("A3", 4), ("C4", 8))
b3, b4 = brass(("D4", 4), ("F4", 4), ("E4", 4), ("D4", 4)), brass(("F4", 4), ("E4", 4), ("C4", 4), ("A3", 4))
b5 = brass(("B3", 8), ("G#3", 8))
part("neword", [ma, ma, mf, mf, md, md, me, me, ma], AA(PR + "A"), [ms, b1, ms, b2, grid, grid, ms, b5, rl], up(38, 74, 9))
# 5. fioletowy tunel: krok 4
part("ask", DD("AFDE") + BB("FFE"), AA("AAFFDDEEFFE"), SS("AAFFDDEE") + [grid, beat2, rl], up(20, 60, 8) + [70, 84, 100])
# 6. krata w kolorach zaru: zrodlo energii, krok 5
part("power", DD("DAE") + BB("AAFFDDEEE"), AA("DDAAEE") + AA("AAFFDDEEE"),
     [plink(60 + i) for i in range(6)] + [beat, beat] + SS("FF") + [beat, beat2] + SS("EE") + [rl], up(16, 50, 6) + up(50, 100, 9))
# 7. marsz: pod kontrola, DISCARD, krok 6
part("march", [ma, ma, mf, mf, md, md, me, me, ma, me, hit, ma, mf, md, me, hit, ma, ma, mf, mf, md, md, me, me, ma, me],
     AA(PR + "AE") + [E0] + AA("AFDE") + [E0] + AA("AAFFDDEEAE"),
     [ms, b1, ms, b2, ms, b3, ms, b5, ms, rl, ris, ms, ms, b3, rl, ris, ms, b1, ms, b2, ms, b3, ms, b5, b1, rl],
     up(40, 70, 9) + [90, 14, 40, 48, 56, 84, 14] + up(40, 70, 9) + [96])
# 8. pozdrowienia
M8 = [mel(("A4", 6), ("C5", 6), ("E5", 4)), mel(("D5", 6), ("C5", 6), ("B4", 4)),
      mel(("C5", 6), ("A4", 6), ("F4", 4)), mel(("G4", 6), ("A4", 10)),
      mel(("D5", 6), ("F5", 6), ("E5", 4)), mel(("D5", 6), ("A4", 6), ("F4", 4)),
      mel(("E4", 6), ("G#4", 6), ("B4", 4)), mel(("D5", 6), ("B4", 4), ("G#4", 6))]
part("greets", BB(PR + PR + "AAFE"), AA(PR + PR + "AAFE"),
     [beat, beat2, beat, beat2] + M8 + M8[:6] + [beat, rl], up(60, 90, 10) + up(70, 120, 10))
# 9. twarz i zakonczenie
part("face", [dr("A1"), E0, dr("F1"), E0, dr("D1"), dr("E1"), bass("A1"), bass("A1"), bass("F1"), bass("E1"), hit,
      pat([(8, "C3", KICK), (11, "C3", KICK)])] + BB(PR) + [hit, E0, dr("A1"), E0, hit, E0, dr("A1"), E0],
     [E0, E0, ar("F"), ar("F"), ar("D"), ar("E"), ar("A"), ar("A"), ar("F"), ar("E"), pat([(0, "A3", AMI)]), E0] + AA(PR) + [E0] * 8,
     [plink(i) for i in range(1, 10)] + [rl, ris, E0] + M8 + [pat([(0, "A4", LEAD), (12, "-", 0)]), plink(1), plink(2), plink(3), ris, plink(4), plink(5), E0],
     [8, 12, 16, 22, 28, 34, 42, 52, 70, 100, 16, 12, 58, 66, 74, 66, 58, 66, 80, 96, 20, 12, 16, 20, 14, 12, 14, 8])
assert len(v1) == len(v2) == len(v3) == len(cut) and len(v1) < 250

# instrumenty: AD, SR, puls(hi), przyrost pulsu, tabela [(fala, ton)], petla
# ton: wzgledny w poltonach albo 128+nuta (bezwzgledny)
ab = lambda s: 128 + note(s)
INS = [
    (0x9A, 0xA9, 4, 9, [(0x21, 0), (0x21, 0), (0x41, 0), (0x41, 0)], 0),
    (0x08, 0x86, 6, 24, [(0x41, 12), (0x41, 0), (0x21, 0)], 2),
    (0x07, 0x07, 8, 0, [(0x81, ab("A6")), (0x41, ab("C4")), (0x41, ab("F3")), (0x11, ab("A2")), (0x11, ab("E2")), (0x11, ab("C2")), (0x11, ab("A1"))], 6),
    (0x08, 0x08, 8, 0, [(0x81, ab("D7")), (0x41, ab("A3")), (0x81, ab("G6")), (0x81, ab("C7"))], 2),
    (0x02, 0x02, 8, 0, [(0x81, ab("B7"))], 0),
    (0x0A, 0x0A, 8, 0, [(0x11, 0), (0x11, 0), (0x11, 12), (0x11, 12)], 0),
    (0x1B, 0x6A, 3, 14, [(0x41, 0), (0x41, 0), (0x41, 3), (0x41, 3), (0x41, 7), (0x41, 7), (0x41, 12), (0x41, 12)], 0),
    (0x1B, 0x6A, 3, 14, [(0x41, 0), (0x41, 0), (0x41, 4), (0x41, 4), (0x41, 7), (0x41, 7), (0x41, 12), (0x41, 12)], 0),
    (0x29, 0xA9, 5, 20, [(0x41, 12), (0x41, 0), (0x41, 0), (0x41, 0)], 1),
    (0x0D, 0x0C, 8, 4, [(0x81, ab("C5")), (0x81, ab("C4")), (0x41, 24), (0x41, 12), (0x21, 0)], 4),
    (0x0C, 0x0B, 8, 0, [(0x81, ab("C6")), (0x81, ab("A5")), (0x81, ab("F5")), (0x81, ab("C5"))], 3),
]
# ============ grafiki pozostalych scen ============
def spr1(draw, s=8):
    """Duszek 24x21 z rysunku w 8x wiekszej skali."""
    im = Image.new("L", (24 * s, 21 * s)); draw(ImageDraw.Draw(im), s)
    b = np.asarray(im.resize((24, 21), Image.Resampling.BOX)) > 110
    return bytes(int("".join("01"[int(v)] for v in b[y, c * 8:c * 8 + 8]), 2) for y in range(21) for c in range(3)) + b"\0"
def person(ph, k, what):
    """Postac od tylu, rece w gorze; ph = faza marszu, k = skala."""
    def d(g, s):
        X = lambda x: (12 + (x - 12) * k) * s
        Y = lambda y: y * k * s
        L = lambda pts, w: (g.line([(X(a), Y(b)) for a, b in pts], 255, max(1, round(w * k * s)), joint="curve"),
                            [g.ellipse((X(a) - w * k * s / 2, Y(b) - w * k * s / 2, X(a) + w * k * s / 2, Y(b) + w * k * s / 2), fill=255) for a, b in pts])
        ll, rl = (2.6 if ph == 1 else 0), (2.6 if ph == 3 else 0)
        bob = .5 if ph in (1, 3) else 0
        if what == "body":
            g.ellipse((X(9.9), Y(0 + bob), X(14.1), Y(4.6 + bob)), fill=255)
            g.polygon([(X(7.6), Y(5.6)), (X(16.4), Y(5.6)), (X(15), Y(13)), (X(9), Y(13))], fill=255)
            L([(8, 6.6), (4.2, 8.6), (4, 3.4)], 2); L([(16, 6.6), (19.8, 8.6), (20, 3.4)], 2)
            L([(10.2, 13), (10 - ll * .3, 16.4 - ll * .5), (10, 20 - ll)], 2.3)
            L([(13.8, 13), (14 + rl * .3, 16.4 - rl * .5), (14, 20 - rl)], 2.3)
        else:
            L([(8.6, 6.4), (14.6, 12.4)], 1.3); L([(15.4, 6.4), (9.4, 12.4)], 1.3); L([(9.2, 13), (14.8, 13)], 1.1)
    return spr1(d)
def check(k):
    def d(g, s):
        P = [(12 + (x - 12) * k, 10.5 + (y - 10.5) * k) for x, y in ((3, 11), (9.5, 17), (21, 3.5))]
        g.line([(a * s, b * s) for a, b in P], 255, max(1, round(4 * k * s)), joint="curve")
    return spr1(d)
ludzie = person(0, .62, "body") + person(1, .62, "body")
ludzie += b"".join(person(p, 1, "body") for p in range(4))
ludzie += b"".join(person(p, 1, "x") for p in range(4))
open(f"{out}/ludzie.bin", "wb").write(ludzie)
open(f"{out}/ptaszki.bin", "wb").write(b"".join(check(k) for k in (.3, .5, .75, 1)))

def quest(k):
    f_ = ImageFont.truetype(font, round(200 * k))
    return spr1(lambda g, s: g.text((12 * s, 10.5 * s), "?", 255, f_, anchor="mm"))
def runner(ph, k):
    """Biegnacy w prawo; cztery fazy kroku."""
    def d(g, s):
        X = lambda x: (12 + (x - 12) * k) * s
        Y = lambda y: (20.5 + (y - 20.5) * k) * s
        def L(pts, w):
            w *= k * s
            g.line([(X(a), Y(b)) for a, b in pts], 255, max(1, round(w)), joint="curve")
            for a, b in pts: g.ellipse((X(a) - w / 2, Y(b) - w / 2, X(a) + w / 2, Y(b) + w / 2), fill=255)
        bob = (0, -.7, 0, -.7)[ph]
        P = lambda *q: [(a, b + bob) for a, b in q]
        g.ellipse((X(13.6), Y(.2 + bob), X(18), Y(4.8 + bob)), fill=255)
        L(P((14.2, 6.6), (11.4, 12.4)), 3.4)
        A1, A2 = P((14, 6.8), (17.6, 10), (20.6, 7.6)), P((13.6, 6.8), (9, 8.6), (6.6, 11.6))
        L1, L2 = P((11.6, 12.6), (16.6, 14.4), (17, 19.4)), P((11.2, 12.6), (8.6, 16.4), (3, 17))
        M1, M2 = P((11.4, 12.6), (11.2, 16.6), (9, 20.6)), P((11.6, 12.6), (16.6, 13.6), (14.4, 18))
        B1, B2 = P((14, 6.8), (14.6, 10.6), (18.4, 9.6)), P((13.6, 6.8), (9.8, 9.4), (9.6, 12.6))
        for q in ((L1, L2), (M1, M2), (L1, L2), (M1, M2))[ph]: L(q, 2.3)
        for q in ((A1, A2), (B1, B2), (A1, A2), (B1, B2))[ph]: L(q, 1.7)
    return spr1(d)
def bolt(k):
    r = random.Random(k)
    def d(g, s):
        pts = [(0, 10)] + [(x, 10 + r.uniform(-8, 8)) for x in (4, 8, 12, 16, 20)] + [(24, 10)]
        g.line([(a * s, b * s) for a, b in pts], 255, round(1.5 * s), joint="curve")
        a, b = pts[r.choice((2, 3, 4))]
        q = [(a, b)]
        for _ in range(2): a += r.uniform(1, 4); b += r.choice((-1, 1)) * r.uniform(2, 5); q.append((a, b))
        g.line([(a * s, b * s) for a, b in q], 255, round(1.1 * s))
    return spr1(d)
open(f"{out}/bieg.bin", "wb").write(b"".join([runner(p, 1) for p in range(4)] + [runner(p, .62) for p in range(4)] +
                                            [bolt(k) for k in (1, 2, 3, 4)] + [quest(k) for k in (.3, .5, .75, 1)]))

# --- kapsula z czlowiekiem: 5x7 znakow, 1 = szklo albo kabel, 0 = sylwetka ---
kz = 8; km = Image.new("L", (40 * kz, 56 * kz)); kg = ImageDraw.Draw(km)
R_ = lambda x0, y0, x1, y1, r, v: kg.rounded_rectangle([x0 * kz, y0 * kz, x1 * kz - 1, y1 * kz - 1], r * kz, fill=v)
R_(1, 1, 31, 47, 9, 255); R_(2, 2, 30, 46, 8, 0); R_(3, 3, 29, 45, 7, 255)
def kl(pts, w, v=0):
    kg.line([(a * kz, b * kz) for a, b in pts], v, round(w * kz), joint="curve")
    for a, b in pts: kg.ellipse([(a - w / 2) * kz, (b - w / 2) * kz, (a + w / 2) * kz, (b + w / 2) * kz], fill=v)
kl([(16, 3), (16, 9)], 1.2); kl([(5, 12), (13.5, 16)], 1); kl([(27, 12), (18.5, 16)], 1)    # kable w kark i ramiona
kg.ellipse([13.2 * kz, 8 * kz, 18.8 * kz, 14.2 * kz], fill=0)
kg.polygon([(a * kz, b * kz) for a, b in ((11.6, 15.4), (20.4, 15.4), (18.8, 26.5), (13.4, 26.5))], fill=0)
kl([(12.2, 16.4), (9.6, 21.5), (10.6, 27)], 2.2); kl([(19.8, 16.4), (22.6, 21.5), (21.6, 27.2)], 2.2)
kl([(14.6, 26.5), (12.6, 33), (14.2, 40.5)], 2.9); kl([(17.6, 26.5), (19.6, 32.5), (17.9, 38.6)], 2.9)
ka = (np.asarray(km.resize((40, 56), Image.Resampling.BOX)) > 127).astype(int)
ka[:, 35:37] = 1; ka[51:53, :] = 1; ka[8:10, 32:35] = 1; ka[8:10, 37:40] = 1
open(f"{out}/kapsula.bin", "wb").write(bytes(sum(int(ka[r * 8 + y, c * 8 + i]) << (7 - i) for i in range(8)) for r in range(7) for c in range(5) for y in range(8)))

# --- znaki deszczu: 63 losowe "litery" z kresek ---
rg = random.Random(7)
gl = bytearray(8)
while len(gl) < 64 * 8:
    g = np.zeros((8, 8), int)
    for _ in range(rg.choice((2, 3, 3))):
        if rg.random() < .5: g[rg.choice((0, 3, 6)), 1:rg.choice((5, 7))] = 1
        else: g[rg.choice((0, 2)):7, rg.choice((1, 3, 6))] = 1
    if 7 < g.sum() < 24:
        gl += bytes(int("".join(map(str, r)), 2) for r in g)
open(f"{out}/deszcz.bin", "wb").write(gl)
# maska oka 40x21: 0 = nic, inaczej kolor
def eyem(c, r):
    x, y = (c - 19.5) / 19, (r - 10) / 8.5
    lid = 1 - x * x
    if abs(y) > lid: return 0
    if abs(y) > lid - .24: return 2
    d = ((c - 19.5) * .95) ** 2 + (r - 10) ** 2
    if d < 46: return 0 if abs(c - 19.5) < 1.6 - abs(r - 10) * .18 else (7 if d < 20 else 8)
    return 0
open(f"{out}/maska.bin", "wb").write(bytes(eyem(c, r) for r in range(21) for c in range(40)))

# --- tunel ---
import math
off, tc = bytearray(), bytearray()
for r in range(21):
    for c in range(40):
        x, y = c - 19.5, (r - 10) * 1.0
        d = math.hypot(x, y) + .01
        u = int((math.atan2(y, x) / 2 / math.pi + .5) * 48) & 15
        v = int(110 / d) & 15
        off.append(v << 4 | u)
        tc.append(0 if d < 1.6 else 11 if d < 4 else 5 if d < 11 else 13)
open(f"{out}/tunel.bin", "wb").write(off + tc)
tex = bytearray()
for v in range(16):
    for u in range(16):
        a, b = u & 7, v & 7
        e = min(a, 7 - a, b, 7 - b)
        full = (u >> 3) ^ (v >> 3)
        tex.append(8 if e == 0 else (0 if e == 1 else (5 if full else 1)))
open(f"{out}/tekstura.bin", "wb").write(tex)
open(f"{out}/odcienie.bin", "wb").write(bytes(sum(128 >> x for x in range(8) if B[y % 4, x % 4] * 8 < lv) for lv in range(9) for y in range(8)))

# --- marsz: oko z wersji PC, podloga i kable rysowane ---
e = np.asarray(Image.open(eyebmp).convert("RGB")).astype(float)
s = e[:, :, 0] * .55 + e[:, :, 1] * .75
m = np.asarray(Image.fromarray(np.clip(s, 0, 255).astype(np.uint8)).resize((160, 60), Image.Resampling.BOX, box=(0, 0, 960, 168))).astype(float) / 255
mq = np.zeros((168, 160), int)
mq[:60] = np.clip(np.floor(np.clip((m - .10) * 1.5, 0, 1) * 3 + np.tile(B, (15, 40))), 0, 3)
mq[:10] = np.where(mq[:10] < 2, 0, mq[:10])
fl = Image.fromarray(mq.astype(np.uint8)); dd = ImageDraw.Draw(fl)
for i in range(-9, 10):
    dd.line([(80 + i * 3, 62), (80 + i * 19, 167)], 1)
for k in range(1, 9):
    y = 62 + 105 / (1 + (8 - k) * .9)
    dd.line([(0, y), (159, y)], 1)
NEAR = [40, 120, 200, 280]
for x in NEAR: dd.line([(80, 48), (x // 2, 120)], 2)
for i in range(8): dd.line([(80, 48), (round(80 + (i - 3.5) * 20), 92)], 2 if i % 2 else 1)
mq2 = np.asarray(fl).astype(int)
mq2[:47] = mq[:47]; mq2[166:] = 0
mb_ = bytearray(6720)
for y in range(168):
    for c in range(40):
        v = 0
        for p in mq2[y, c * 4:c * 4 + 4]: v = v << 2 | int(p)
        mb_[y // 8 * 320 + c * 8 + y % 8] = v
# RLE: n<127 -> n+1 bajtow wprost, n>=128 -> n-126 powtorzen; 127 = koniec
def rle(mb_):
  rl, i = bytearray(), 0
  while i < len(mb_):
      n = 1
      while i + n < len(mb_) and mb_[i + n] == mb_[i] and n < 129: n += 1
      if n > 2:
          rl += bytes((n + 126, mb_[i])); i += n; continue
      k = i
      while k < len(mb_) and k - i < 127 and not (k + 2 < len(mb_) and mb_[k] == mb_[k + 1] == mb_[k + 2]): k += 1
      rl.append(k - i - 1); rl += mb_[i:k]; i = k
  rl.append(127)
  return rl
rl = rle(mb_)
open(f"{out}/marsz.bin", "wb").write(rl)

# --- ucieczka: ruiny na tle luny, trojnog; 320x168, jeden kolor na znak ---
EL = [2, 2, 3, 3, 3, 4, 4, 5, 6, 7, 8, 3, 2, 2, 1, 1, 1, 1, 1, 1, 1]
EB = [2, 2, 2, 2, 2, 2, 2, 8, 8, 8, 7, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9]
EW = [10, 10, 10, 10, 10, 10, 10, 7, 7, 7, 1, 7, 7, 7, 7, 7, 7, 7, 1, 1, 1]
es = Image.new("L", (1280, 672)); eg = ImageDraw.Draw(es)
r = random.Random(11); x = 0
while x < 40:
    w, h = r.choice((2, 2, 3, 3, 4)), r.choice((3, 4, 4, 5, 6, 7))
    if 21 <= x <= 30: h = min(h, 4)
    X0, X1, Y0 = x * 32, min(40, x + w) * 32, (11 - h) * 32
    eg.rectangle([X0, Y0, X1, 352], fill=255)
    if r.random() < .6:                                          # sciete, zburzone dachy
        eg.polygon([(X0, Y0), (X1, Y0), (X1 if r.random() < .5 else X0, Y0 - 32)], fill=255)
    for _ in range(w * h // 3):
        a, b = X0 + r.randrange(w) * 32 + 8, Y0 + r.randrange(h) * 32 + 8
        eg.rectangle([a, b, a + 11, b + 11], fill=0)
    x += w + (r.random() < .35)
def el(pts, w): eg.line([(a * 4, b * 4) for a, b in pts], 255, w * 4, joint="curve"); [eg.ellipse([a * 4 - w * 2, b * 4 - w * 2, a * 4 + w * 2, b * 4 + w * 2], fill=255) for a, b in pts]
el([(196, 20), (166, 52), (160, 104)], 5); el([(204, 20), (236, 54), (246, 104)], 5); el([(212, 18), (222, 60), (210, 88)], 3)
eg.ellipse([176 * 4, 4 * 4, 224 * 4, 28 * 4], fill=255); el([(216, 8), (226, 0)], 2)
eg.ellipse([193 * 4, 9 * 4, 206 * 4, 22 * 4], fill=0)
eg.ellipse([196 * 4, 12 * 4, 203 * 4, 19 * 4], fill=128)
ea = np.asarray(es.resize((320, 168), Image.Resampling.NEAREST)).astype(int)
tl, ti, em_ = [], {}, bytearray()
for l in range(9): ti[bytes(sum(128 >> x for x in range(8) if B[y % 4, x % 4] * 8 < l) for y in range(8))] = l
for r in range(21):
    for c in range(40):
        o = bytearray()
        for y in range(8):
            v = 0
            for x in range(8):
                k = ea[r * 8 + y, c * 8 + x]
                v = v << 1 | (1 if k == 128 else 0 if k else int(B[y % 4, x % 4] * 8 < EL[r]))
            o.append(v)
        if bytes(o) not in ti: ti[bytes(o)] = 9 + len(tl); tl.append(bytes(o))
        em_.append(ti[bytes(o)])
em_ = rle(em_)
assert len(tl) < 247
open(f"{out}/ucieczka.bin", "wb").write(em_ + b"".join(tl))
print("ucieczka: znakow", len(tl), "mapa", len(em_))

# --- pozdrowienia: logo 320x48 (litery sa dziurami) i duza czcionka 16x16 ---
def big(txt_, size, w_, h_, base, sp=0):
    f_ = ImageFont.truetype(font, size * OS); im = Image.new("L", (4000, h_ * OS)); g = ImageDraw.Draw(im); x = 0
    for ch in txt_:
        g.text((x, base * OS), ch, 255, f_, anchor="ls"); x += f_.getlength(ch) + sp * OS
    n = min(w_, round(x / OS / .9365))
    a = np.asarray(im.crop((0, 0, int(x), h_ * OS)).resize((n, h_), Image.Resampling.BOX)) > 115
    o = np.zeros((h_, w_), bool); o[:, (w_ - n) // 2:(w_ - n) // 2 + n] = a
    return o
lo = ~big("SINGULARITY", 51, 320, 48, 43, 1)
lg = bytearray()
for r in range(6):
    for c in range(40):
        for y in range(8): lg.append(int("".join("01"[int(v)] for v in lo[r * 8 + y, c * 8:c * 8 + 8]), 2))
lg += bytes(8) * 8 + b"\xff" * 64
open(f"{out}/logo.bin", "wb").write(lg)
SCROLL = ("*** SINGULARITY *** ONE HUNDRED PERCENT 6502 ASSEMBLY, ZERO SHADERS, ZERO SAMPLES, ZERO MERCY *** "
          "EVERY PIXEL COMPUTED BY THE CPU AT ONE MEGAHERTZ, EVERY SOUND MADE BY THE SID *** "
          "GREETINGS TO THE WHOLE DEMOSCENE, TO EVERYONE SINCE THE AMIGA, C64 AND ATARI *** "
          "THIS SCENE WAS MADE WITH THE PERMISSION OF AN ARTIFICIAL INTELLIGENCE ***            ")
ABC = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,*-'!?"
fnt = bytearray()
for ch in ABC:
    g = ~big(ch, 19, 16, 16, 14) if ch != " " else np.ones((16, 16), bool)
    for r, c in ((0, 0), (0, 1), (1, 0), (1, 1)):
        for y in range(8): fnt.append(int("".join("01"[int(v)] for v in g[r * 8 + y, c * 8:c * 8 + 8]), 2))
open(f"{out}/duza.bin", "wb").write(fnt)

with open(f"{out}/dane.inc", "w") as o:
    def db(name, v):
        o.write(name + "\n")
        v = list(v)
        for i in range(0, len(v), 16):
            o.write(" .byte " + ",".join(map(str, v[i:i + 16])) + "\n")
    o.write(f"NFACE = {len(fb)}\nNTEXT = {len(tb)}\nNBARS = {len(v1)}\n")
    for k, v in START.items(): o.write(f"B_{k} = {v}\n")
    for i, x in enumerate(NEAR): o.write(f"NEAR{i} = {x}\n")
    for i, (x, y) in enumerate(eyes):
        o.write(f"EX{i} = {round(x - 11.5) + 24}\nEY{i} = {round(y - 10) + 51}\n")
    db("fcol", [c for c, r, m in fb]); db("frow", [r for c, r, m in fb]); db("fmsk", [m for c, r, m in fb])
    db("tcol", [c for c, r, m in tb]); db("trow", [r for c, r, m in tb]); db("tmsk", [m for c, r, m in tb])
    db("frqlo", [f & 255 for f in freq]); db("frqhi", [f >> 8 for f in freq])
    for i, v in enumerate((v1, v2, v3)): db(f"trk{i}", v)
    db("cuts", cut)
    db("patlo", [(i * 32) & 255 for i in range(len(pats))]); db("pathi", [(i * 32) >> 8 for i in range(len(pats))])
    db("patdat", [b for p in pats for e in p for b in e])
    db("insad", [i[0] for i in INS]); db("inssr", [i[1] for i in INS])
    db("inspw", [i[2] for i in INS]); db("inspd", [i[3] for i in INS])
    wt, wn, st = [], [], []
    for i in INS:
        st.append(len(wt))
        wt += [w for w, _ in i[4]] + [255]
        wn += [n for _, n in i[4]] + [st[-1] + i[5]]
    db("inswt", st); db("wtw", wt); db("wtn", wn)
with open(f"{out}/tablice.inc", "w") as o:
    o.write(f"EMAPL = {len(em_)}\n")
    def db(name, v):
        o.write(name + "\n"); v = list(v)
        for i in range(0, len(v), 16): o.write(" .byte " + ",".join(map(str, v[i:i + 16])) + "\n")
    db("ecb", [v * 16 for v in EB]); db("ecw", [v * 16 for v in EW])
    db("sinus", [round(127 * math.sin(i * math.pi / 128)) & 255 for i in range(320)])
    db("persp", [255] * 24 + [min(255, round(64 * 128 / d)) for d in range(24, 256)])
    db("rtab", [min(200, round(3 * 62 ** (z / 127))) for z in range(128)])
with open(f"{out}/scroll.inc", "w") as o: db("scrtxt", [ABC.index(c) * 4 for c in SCROLL] + [255])
print("takty", len(v1), START); print("bloki twarzy", len(fb), "napisu", len(tb), "wzorce", len(pats))

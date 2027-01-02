"""Pakuje program C64 (LZ, optymalny podzial) i dokleja rozpakowanie: pakuj.py WE.prg WY.prg
0 = koniec; 1-127 = tyle bajtow wprost; 128+ = kopia: bity 0-5 dlugosc-3, bit 6 = 2-bajtowe cofniecie"""
import sys, subprocess, os
raw = open(sys.argv[1], "rb").read()
assert raw[:2] == b"\x01\x08"
d = raw[2:]; n = len(d)
best = [None] * n                    # najdluzsze kopie: bliska (do 256) i daleka
chain = {}
for i in range(n):
    k = d[i:i + 3]; near = far = (0, 0)
    if len(k) == 3:
        L = chain.setdefault(k, [])
        for j in reversed(L[-400:]):
            o = i - j
            cur = near if o <= 256 else far
            if cur[0] == 66: 
                if o > 256: break
                continue
            m = 3
            while m < 66 and i + m < n and d[j + m] == d[i + m]: m += 1
            if m > cur[0]:
                if o <= 256: near = (m, o)
                else: far = (m, o)
        L.append(i)
    best[i] = (near, far)
INF = 1 << 30
cost = [INF] * n + [0]; step = [None] * n
for i in range(n - 1, -1, -1):
    for m in range(1, min(127, n - i) + 1):
        c = cost[i + m] + 1 + m
        if c < cost[i]: cost[i], step[i] = c, (m, 0)
        elif m > 8 and cost[i] < c - 2: break
    for (mx, o), b in zip(best[i], (2, 3)):
        for m in range(3, mx + 1):
            if cost[i + m] + b < cost[i]: cost[i], step[i] = cost[i + m] + b, (m, o)
out, i, lim = bytearray(), 0, []
while i < n:
    m, o = step[i]
    if not o: out.append(m); out += d[i:i + m]
    elif o <= 256: out += bytes((128 | m - 3, o - 1))
    else: out += bytes((192 | m - 3, o - 1 & 255, o - 1 >> 8))
    i += m; lim.append((i, len(out)))
out.append(0)
base = 0x10000 - (len(out) + 255 & ~255)   # koniec pamieci; przenoszone sa cale strony, nie moga wyjsc za $ffff
assert all(0x801 + a <= base + b for a, b in lim), "zapis dogania odczyt"
here = os.path.dirname(os.path.abspath(__file__))
tmp = sys.argv[2] + ".lz"; open(tmp, "wb").write(out)
subprocess.check_call(["64tass", "-C", "-a", "-q", "-D", f"BASE={base}", "-I", os.path.dirname(os.path.abspath(tmp)),
                       os.path.join(here, "rozpakuj.asm"), "-D", f'PLIK="{os.path.basename(tmp)}"', "-o", sys.argv[2]])
os.remove(tmp)
print("surowy", n, "spakowany", os.path.getsize(sys.argv[2]))

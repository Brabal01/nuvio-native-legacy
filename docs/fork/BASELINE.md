# Baseline a benchmarky

## Host (změřeno, 15.12.2026, Windows, clang 21 — Swift toolchain)

Mikro-benchmark `tools/bench/bench_ptv.c` (200 000 iterací, čistá aritmetika
`perfiltv.c`, `-O2`). Hodnoty v ns/op **na hostu**; nejsou to čísla z TV a
nesmí se tak prezentovat. Slouží jako regresní měřítko mezi buildy (CI je
publikuje jako artefakt `relatorio-perf-host-<sha>`).

| funkce | běh 1 | běh 2 |
|---|---|---|
| `ptv_padrao(PTV_TPK, 1108)` | 4,08 ns | 6,57 ns |
| `ptv_decidir` | 7,18 ns | 12,16 ns |
| `ptv_dimensoes` (PNG 1920×1080) | 2,04 ns | 3,99 ns |
| `ptv_partida_legado("Mali-TDVX")` | 5,73 ns | 6,42 ns |

Závěr: rozhodovací aritmetika je na hostu zanedbatelná (jednotky ns). Na TV
tedy její cena není problém; problém třídy 2019 je GPU fill (viz audit).

Reprodukce na Linux/macOS:

```bash
cc -std=c11 -O2 -Wall -Wextra -Isrc -DNV_TPK \
  src/perfiltv.c tools/bench/bench_ptv.c -o bench_ptv
./bench_ptv 200000
```

## TV (upstream, reálné záznamy téže třídy — ne měření fork­u)

- Registro D1 8825 (Tizen 5.0, 2019, 1108 MB, Mali-TDVX): domovská obrazovka
  22–29 fps, nejhorší snímek 68 ms (clr 62 ms), žebřík do té doby startoval
  na stupni 0.
- S rozpočtem textur 48 MB: cache se točila (~150 evikcí/3s okno); proto
  64 MB pro pásmo <1200 MB v PTV_TPK.

## TV (cílová UE50RU7092) — baseline k naměření dle checklistu

Před/po se měří na stejné TV, stejných nastaveních a stejné síti, nástroji
aplikace: `FPS=` reporty z logu (3s okna), overlay Nastavení → Výkon této TV →
Měřidlo výkonu (`desempenho`), a regresní brána `tests/fps_gate.sh` proti
uložené baseline `fps-cena-base`. Konkrétní kroky: TV_TEST_CHECKLIST.md.

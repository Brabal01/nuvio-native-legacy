# Architektura (fork Brabal01, větev feature/v1-foundation)

Základ: upstream `iqui27/nuvio-native-legacy`, verze aplikace **2.0.8**
(`deploy/app/appinfo.json`), báze `cfff24c5f` na `origin/master`.
Fork přidává jen tenké, izolované vrstvy (viz níže); jádro zůstává upstream.

## Tok vykreslování (.tpk)

- Host .NET (`tizen-tpk/`, pro Tizen 4/5 `NuvioTpk40/Program40.cs`) otevře
  GL okno a volá C jádro každý snímek. Na Tizen 4/5 se `libnuvio.so` načítá
  přes `memfd` nebo vlastní ELF loader, protože UEP blokuje `dlopen` ze souboru.
- `src/main.c` — hlavní smyčka: aktualizace stavu, `tex_bombear(3)` (max. 3
  uploady textur za snímek), kreslení, swap. Vsync přes `SDL_GL_SetSwapInterval`.
- `src/gfx.c` — SDL2/GLES2 kreslení, shader pípy, blur, sklo.
- `src/gpunivel.c` — adaptivní GPU žebřík (viz PERFORMANCE_AUDIT.md).
- `src/tex_cache.c` — cache textur: decode mimo kreslicí vlákno (2 decode
  vlákna), až 4 síťová vlákna (aktivní počet dle RAM), LRU s rozpočtem MB,
  lookahead prefetch, odmítání požadavků mimo viditelné okno.
- `src/perfiltv.c` — jediná tabulka rozpočtů dle zařízení (RAM + třída GPU):
  textura MB, síťová vlákna, strop hera. Bez SDL/GL, testovatelná na hostu.
- `src/rede.c` — HTTP přes dlopen curl; pod `NV_TPK40` bez TLS
  (`_Thread_local` nahrazeno `pthread_key`), jinak by ELF loader odmítl .so.
- `src/video_tpk.c` — nativní Samsung přehrávač (hardwarový decode, AVPlayer).
- `src/diagnostico.c` — opt-in měření TV, výběr profilu, odeslání anonymního
  reportu (bez tokenů/URL účtu).
- `src/desempenho.c` — volitelný FPS overlay v hodinové liště (výchozí vypnut).

## Změny fork­u (pouze tyto)

| Soubor | Změna |
|---|---|
| `src/perfiltv.h/.c` | `ptv_partida_legado()` — predikát „.tpk + slabá GPU“ |
| `src/gpunivel.c` | `partida_legado()` — start žebříku na stupni 2 pro tuto třídu |
| `tests/ptv_legado.*` | host test predikátu a profilu 1108 MB |
| `tools/bench/` | host micro-benchmark rozhodovací aritmetiky (rotulováno) |
| `.github/workflows/tpk40-legacy.yml` | CI: host testy + build jen NuvioTpk40 |
| `docs/fork/` | tato dokumentace |

Identita balíčku, ID aplikace a podepisování se **nemění** (stejný
`NuvioTpk40`, stejný kanál aktualizací přes `libnuvio-<v>-tpk40-arm.so`).

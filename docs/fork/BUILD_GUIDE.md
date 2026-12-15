# Build guide — NuvioTpk40 (fork)

## Rychlý build v CI (doporučeno)

Workflow **TPK40 Legacy (fork)** (`.github/workflows/tpk40-legacy.yml`):
push na `master`/`feature/**` → host testy (`ptv_legado`, `perf_tv`, bench) →
Docker ARM build **pouze** `NuvioTpk40` (`NV_TPK_PACOTES=NuvioTpk40`,
`NV_TPK_SEM_DTS=1`) → artefakt `NuvioTpk40-<sha>` s `.tpk` + `build-info.txt`
(commit, verze, datum, SHA-256). Balíček je **nepodepsaný** — podepisuje se
per-DUID až Apps2Samsung při instalaci.

## Lokální build (Linux/macOS, nebo WSL2)

Vyžaduje Docker (ARM emulace), .NET 8 SDK a ffmpeg (pro `tools/tizen-art.sh`):

```bash
bash tools/tpk.sh                      # všechny 4 balíčky (pomalé)
NV_TPK_PACOTES=NuvioTpk40 bash tools/tpk.sh   # jen Tizen 4/5 (cíl fork­u)
```

Výstup: `build/tpk/Nuvio-<verze>-NuvioTpk40.tpk` +
`libnuvio-<verze>-tpk40-arm.so` (příloha auto-aktualizace).
`tools/tpk.sh` sám selže, pokud `libnuvio-tpk40.so` obsahuje PT_TLS,
relokace `R_ARM_TLS_*`/`__tls_get_addr` nebo postrádá `DT_HASH`.

První build stahuje a kompiluje statické závislosti (SDL2, SDL2_image,
SDL2_ttf, libwebp, libass…) do `${NUVIO_TPK_CACHE:-~/.cache/nuvio-tpk}`;
v CI se cache obnovuje mezi běhy. `local.properties` (klíče Supabase/TMDB…)
čte `tools/env.sh`; bez něj vznikne build s prázdnými hodnotami — pro
CI/offline účely použitelný, pro funkční přihlášení je nutné jej dodat
(nikdy necommitovat).

Na Windows hostu tohoto sezení nebyl Docker ani WSL nainstalován, proto
lokální build neproběhl; jediný použitý způsob je CI výše.

## Host testy bez TV

```bash
bash tests/ptv_legado.sh   # predikát partida legada + profil 1108 MB
bash tests/perf_tv.sh      # formátovač/agregátor perftv (vyžaduje SDL2 hlavičky)
```

Většina ostatních `tests/*.sh` je psaná pro macOS (`-framework OpenGL`,
Homebrew SDL) a v linuxovém CI se nespouští; běží u upstream vývojáře.

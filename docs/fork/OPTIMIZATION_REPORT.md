# Zpráva o optimalizaci V1 (feature/v1-foundation)

Báze upstream `cfff24c5f` (aplikace 2.0.8). Detaily: PERFORMANCE_AUDIT.md a
BASELINE.md. Tato zpráva shrnuje, co je hotové, změřené a co zbývá na TV.

## Provedené změny

1. **Partida legada Samsung** (`src/perfiltv.*`, `src/gpunivel.c`):
   .tpk + slabá GPU + Automatico startuje GPU žebřík na stupni 2 místo 0.
   Odstraňuje opakované desítky sekund trhání při každém startu u třídy
   2019 (upstream záznam D1 8825: 22–29 fps, fill-bound). Zotavení
   automatické; ruční preference a ostatní platformy nedotčeny.
2. **CI pro NuvioTpk40** (`.github/workflows/tpk40-legacy.yml`): upstream
   workflow TPK40 vůbec nestavěl. Nově: host testy → build pouze Tpk40 →
   artefakt s metadaty (commit, verze, datum, SHA-256). Unsigned záměrně.
3. **Host benchmark** (`tools/bench/`): mikro-měření rozhodovací aritmetiky,
   explicitně rotulováno jako host-only; v CI jako artefakt.
4. **Test** (`tests/ptv_legado.*`): predikát + profil pásma 1108 MB.
5. **Dokumentace** (`docs/fork/`): architektura, audit, baseline, profil TV,
   build guide, TV checklist, upstream sync, roadmap, tato zpráva.

## Změřeno (host, skutečně spuštěno)

- `tests/ptv_legado`: **OK** (clang, `-DNV_TPK`, Windows host).
- `tools/bench/bench_ptv` 200k iterací: jednotky ns/op (viz BASELINE.md).
- `gpunivel.c` syntaxní kontrola v test konfiguraci (NV_WEBOS stub): OK;
  v NV_TPK konfiguraci na Windows neověřeno (chybí EGL/dlfcn hlavičky) —
  skutečný gate je Docker build v CI.
- YAML nového workflow: validní (python yaml).

## Není změřeno / vyžaduje TV

- Efekt partida legada na UE50RU7092 (fps, clr podíl, chování žebříku).
- CI build Tpk40 v GitHub Actions dosud neběžel (workflow je nový).
- `tests/perf_tv.sh` a macOS testy žebříku v linuxovém CI — ověřit prvním
  během; skripty jsou upstream a neměnily se.

## Ověření na TV

Vyplnit dle TV_TEST_CHECKLIST.md po instalaci buildu z CI na UE50RU7092:
detekce GPU/RAM z logu, baseline fps před/po, funkční regrese, 30min stabilita.

## Limity V1

- Žádné změny v přehrávači, síti, cache ani hlavní smyčce (bez TV důkazů je
  upstream řešení ponecháno).
- Lokální TPK artefakt nevznikl (na hostu chybí Docker i WSL); build zajišťuje
  CI. Po prvním úspěšném běhu workflow sem zapsat odkaz na run a SHA-256.

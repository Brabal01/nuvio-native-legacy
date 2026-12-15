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

## V1.1 (větev feature/v1-1-deep-performance)

Commity `f8fe95be8`, `ac7797231` nad V1:

1. **Strop 20 fps v klidu** (`src/idlecap.h`, `src/main.c`): po 3 s bez
   události/uploadu, bez přehrávače/trailera/videa/fpscény a bez čekající
   artu čeká smyčka na událost s rozpočtem 50 ms/snímek
   (`SDL_WaitEventTimeout`, událost se vrací do fronty). Platí jen pro
   NV_TPK + slabou GPU. Statická obrazovka tak přestává pálit 60 plných
   snímků/s na fill-bound GPU; input latence se nemění (probuzení
   v okamžiku události). Pravidlo je čistá aritmetika, test
   `tests/idlecap.sh` **OK** (host clang).
2. **Měření latence vstupu** (`[lat]` v logu, stejné 3s okno jako FPS=):
   max/průměr tecla→swap na daném přístroji. Slouží k ověření (1) na TV.
3. **Bezpečnost aktualizací**: build fork­u (`-DNV_FORK`, CI přes
   `NUVIO_EXTRA_CFLAGS`) se dotazuje na release tohoto repozitáře, ne
   upstream `iqui27` — `.so` se tedy tiše nenahradí upstream buildem.
   Remote `upstream` v lokální kopii nastaven.

Fáze 4–11 byly ověřeny v kódu: home se kreslí po řadě (markery prvního
vykreslení), streamy se ověřují paralelně (`fonteparalela`), pozadí je
omezené (decode/síť vlákna dle tabulky, agenda aktualizace ~6 h). Bez
TV dat nebyla změna opodstatněná; adaptivní rozlišení UI už upstream má
(cílový 720p/1080p target, nezávislý na rozlišení videa).

## Ověření na TV (V1.1)

Podle TV_TEST_CHECKLIST.md doplnit: po 3 s klidu má FPS okno klesnout
k ~20 (klid), `[lat]` max po probuzení nemá růst oproti V1 a po stisku
klávesy má obraz okamžitě reagovat. CI build s `NV_FORK` ověřuje kompilaci
všech změn v Docker ARM.

## V1.2 (větev feature/v1-2-performance-hardening)

Opravy V1.1 (commit `1d029f7fd`) a release inženýrství (`69aedbb41`):

1. **Pacing deadline** — V1.1 čekala 50 ms před kreslením, takže s 40 ms
   renderem dávala ~11 fps místo 20. Nově se čeká po swapu jen zbytek do
   50 ms od začátku snímku (`idlecap_restante`); test pro 5/16/25/40/50/62/100 ms.
2. **Žádný PushEvent** — událost, která probudí pacing, se zpracuje jako
   první v dalším snímku přímo (pořadí KEYDOWN/KEYUP, rychlá navigace).
3. **Izolace od GPU žebříku** — klidový snímek se nepočítá jako jank a není
   „eligible“ pro gpunivel (žebřík z klidu ani nestoupá, ani neklesá).
4. **[lat] v2** — fila (carimbo SDL → retirada) oddělená od total
   (carimbo → swap), p50/p95/p99/max z ohraničeného anelu 256 vzorků
   (`latmed.h`, test `tests/latmed.sh` OK). Formát FPS= beze změny.
5. **Reverzibilita bez reinstalace** — soubor `sem-idlecap` v datové složce
   aplikaci vypne klidový strop (kontrola při startu, řádek `[fork]` v logu).
6. **CI**: `testes-host` nově spouští i `idlecap.sh`/`latmed.sh` (V1.1 je
   nespouštěla, i když test existoval); build po kompilaci ověřuje
   `strings` kontrolou, že obě `.so` nesou fork URL a ne upstream
   (NV_FORK skrz Docker). Tag `+fork` ve verzi a `[fork]` při startu.
7. **Build flag audit**: `NV_TPK_SEM_DTS=1` v CI přeskočí jen stavbu
   FFmpeg prefixu pro 6+; NuvioTpk40 FFmpeg/DTS nikdy neměl (upstream
   chování beze změny) — žádná kodeková ztráta pro Tpk40.

## V2.0 (větev feature/v2-modern-tv-experience)

První etapa moderního TV zážitku (design systém + preview), ne redesign
všech obrazovek:

1. **Design tokeny** `src/theme2.h`: Classic = stávající hodnoty upstreamu,
   Modern = hlubší uhlově modré pozadí + větší rádius fokusu. Test
   `tests/theme2.sh` **OK** (MSVC host).
2. **Modern theme zapojeno**: `fork-tema.txt` s `moderno` → layout
   Dinamica (existující Apple-TV styl upstreamu) přes nový
   `ajustes_definir_home_layout` + blend pozadí za corviva v main.c.
   Bez souboru beze změny.
3. **UI preview workflow** (`.github/workflows/ui-preview.yml` +
   `tools/preview-shot.sh`): Linux Xvfb + SDL renderuje skutečné obrazovky
   aplikace (harness `ajustes_shot`, 12 scén) a publikuje PNG artefakty.
   Limit: Modern theme se v shotech nezobrazí (aplikuje se v main.c mimo
   harness) — zdokumentováno, nefalšováno.
4. Funkční matice a desktop preview: `FEATURE_MATRIX.md`,
   `DESKTOP_PREVIEW.md` (WSL/Linux cesta, na tomto Windows hostu nebyla
   spustitelná).

Vědomě **neuděláno** ve V2.0: přepis domovské/details/streamů/overlay/
hledání (upstream už má Dinamica layout, paralelně ověřované streamy i
paralelní HOME řádky; plný redesign na existující C rendereru je samostatná
fáze V2.1 na desktop preview datech), nastavení UI pro fork přepínače
(data-soubory jako upstream fps-cena pattern), screenshoty Modern.

## V2.1 (větev feature/v2-1-actual-ui-transformation)

Opravy kritických chyb V2.0 (`b8edbff8c`) + preview/CI (`76c22566f`):

1. **Kompilace**: `tema2Moderno/tema2Atual` se používaly před deklarací
   (main.c ~1640 vs ~1847) — V2.0 se vůbec nekompilovala celá; žádný CI běh
   do té doby nedokončil, takže to nikdo nechytl. Odstraněno přesunem
   aplikace tématu do `ajustes_iniciar()` → `tema2_iniciar()`.
2. **Destrukce preference**: V2.0 `gravar()` přepisoval `AJ_HOME_LAYOUT`.
   Nově runtime override bez zápisu; Classic ho uvolní a vrátí uloženou
   volbu uživatele. Soubor `fork-tema.txt` má přednost jen jako opt-in;
   bez něj se preference nikdy nepřepisuje.
3. **Parser**: exaktní `moderno`/`classico` (testy na prefixy/sufixy/bílý znak).
4. **Pozadí**: theme fundo se vkládá do cíle interpolace v corviva
   (`fundo_base`), ne blendem přes aktuální stav po `corviva_quadro`.
5. **Preview**: harness předtím abortoval (exit 134) bez logu v artefaktu;
   nový skript zachytává log, používá software GL a workflow generuje
   Classic i Modern varianty (téma se teď aplikuje i v shotech).
6. **CI separace**: TPK40 ARM build jen master/manual; feature větve
   používají ui-preview (pure testy + Linux kompilace + screenshoty).

**Blokátor (Phase 9)**: řádek v Nastavení pro Theme vyžaduje zásah do
enum/`valor[]` persistence včetně migrační logiky v `ajustes.c` (~10 míst
pro jeden existující přepínač typu medidor) a do lokalizačních tabulek;
špatný index by poškodil uložené volby uživatelů. Do vyřešení zůstává
aktivace přes `fork-tema.txt` (vzor upstream `fps-cena`/`sem-idlecap`).

## V2.2 (větev feature/v2-2-functional-preview-and-ui)

1. **Příčina preview selhání nalezena a opravena**: shot harnessy žádají
   desktop GL 2.1 kontext, ale `gl_compat.h` mimo macOS kompiloval shader
   prefix jako GLES (`precision mediump float;`) — desktop GLSL to odmítl a
   `gfx_iniciar()` abortoval (exit 134). Nová větev `NV_DESKTOP_GL`
   (stejný osvědčený desktop postup jako macOS: GL/gl.h, EXT FBO,
   GLSL 1.20), definovaná jen preview-shot skriptem fork­u. Produkční
   linux build (GLES2+EGL) beze změny.
2. **Diagnostika**: `gfx_iniciar()` loguje GL_VERSION/RENDERER/GLSL,
   shader/link chyby mají `fflush` (abort už je neztratí v bufferu).
3. **Povinný build gate**: ui-preview workflow nově spouští
   `bash tools/linux.sh --build` (kompletní aplikace vč. main.c) jako
   samostatný krok vedle pure testů a shotů.
4. **Theme v Nastavení**: nová lokální volba „Tema da interface (fork)“
   (Classic/Modern) v Aparência, append-only `AJ_FORK_TEMA`
   (`forkTemaLocal`), mimo účet i `soNaTv`. Přepnutí aplikuje okamžitě
   (fundo v corviva, layout Dinamica runtime override bez zápisu do
   `AJ_HOME_LAYOUT`). Precedence: `fork-tema.txt` (recovery) > Nastavení
   > Classic.
5. **Token superficie zapojen**: placeholder karty (`NV_COR_ESQUELETO_*`)
   jsou teď živá proměnná z tématu (Classic identických 0.173).

## V2.3 (větev feature/v2-3-premium-home)

Viditelné změny a funkční přepínače (`c82b2aab7`):

1. **Home Modern tokeny**: anel fokusu, progress bar Continue Watching a
   metadagy používají token `acento`; titulky řádků interpolují
   `texto2→texto`. Classic beze změny (cor viva artu).
2. **Poster size**: Pequeno/Padrao/Grande násobí `gfx_poster_k()` jen na
   home (0.85/1.0/1.18); decode šířka se odvozuje z kreslené šířky, takže
   velké art se nestahuje zbytečně.
3. **Performance přepínače**: Idle pacing Auto/Off (živě, `sem-idlecap`
   zůstává jako emergency override s předností) a Samsung legado
   Auto/Off (příští start, ladder zachován) — obojí v Aparência→Tela
   sekci výkonu, lokální (`forkIdlecapLocal`/`forkLegadoLocal`).
4. **Czech First**: opt-in preset; při zapnutí uloží předchozí
   legenda/audio do `fork-cs-antes.txt` a nastaví index `cs` z
   `ling_opcao_codigo`; při vypnutí obnoví. Výchozí řazení streamů nemění.
5. **Viditelnost řádků**: upstream `fileiras` už skrývání katalogů má
   (`fil_oculta`, OC_PESSOA) — fork neduplikuje; ověřit v UI na TV.

CI: linux build gate běžel při poslední kontrole stále (annotace prázdné);
screenshoty Classic/Modern z preview workflow. Žádné TV číslo se netvrdí.

## V2.4 (větev feature/v2-4-first-playable-release)

1. **CI ověřeno z API**: V2.2 ui-preview běh `49657912773` = **success**
   (linux build ✓ 22:00:33–22:02:38, screenshoty Classic+Modern ✓,
   artefakt `screenshots-ajustes-740f65…` existuje). Desktop GL oprava
   z V2.2 tedy funguje na reálném runneru, ne jen v teorii. V2.3 běh
   `49658914233` při poslední kontrole in_progress (linux build).
2. **Czech First přepracováno**: místo přepisu `AJ_LEG_LINGUA/AJ_AUD_LINGUA`
   je teď efektivní override přímo v `ling_legenda()/ling_audio()` —
   uložené preference ani účet se nepřepisují, zapnutí/vypnutí působí
   okamžitě, sekundární jazyky nedotčeny, žádný backup soubor k poškození.
3. **Lokalizace kompletní pro fork volby**: 11 nových klíčů (6 labelů +
   5 popisů) vloženo do `idioma_tab.h` a všech 29 paralelních tabulek
   (CZ vlastní překlady, EN vlastní, ostatní EN placeholder dle upstream
   praxe). `tools/idiomas.py` ověřuje: **6382×29 OK** (pořadí, zarovnání,
   printf markery). Volby voleb používají existující klíče
   (Clássico/Pequeno/Padrão/Grande/Automática/Desligado).
4. **Poster faktor** přesunut do čisté funkce `tema2_poster_fator`
   (testováno); log startu obsahuje `fork-v2.4`.
5. **Instalace/rollback**: `docs/fork/INSTALL_TPK40.md`.

## Limity V1

- Žádné změny v přehrávači, síti, cache ani hlavní smyčce (bez TV důkazů je
  upstream řešení ponecháno).
- Lokální TPK artefakt nevznikl (na hostu chybí Docker i WSL); build zajišťuje
  CI. Po prvním úspěšném běhu workflow sem zapsat odkaz na run a SHA-256.

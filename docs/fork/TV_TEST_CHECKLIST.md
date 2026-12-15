# Checklist ověření na fyzické Samsung UE50RU7092

Projít v pořadí. U každého kroku zapsat výsledek + relevantní řádky logu.
Nic z tohoto nelze nahradit host měřením.

## 1. Instalace

- [ ] Nainstalovat `NuvioTpk40.tpk` přes Apps2Samsung (ověřit, že instalace
      **ne** skončí chybou 118014 — ta znamenala balíček s `drminfo`).
- [ ] První start: přihlášení účtem Nuvio, načtení profilů/doplňků/historie.

## 2. Detekce zařízení (potvrzení předpokladů)

- [ ] Log obsahuje `[gl] GL_RENDERER=...` — zapsat přesnou hodnotu.
- [ ] Log obsahuje `[gl] ... | TV ... / Tizen ...` — model a verzi Tizen.
- [ ] Řádek `[perfil] tpk mem=...MB -> tex=... fios=... heroi=...` —
      očekáváno `tex=64 fios=2 heroi=1280` pro RAM <1200 MB.
- [ ] Řádek `[gpu-nivel] Samsung legado: ...` — partida legada je aktivní
      (jen s efekty = Automatico). Pokud chybí, zkontrolovat GL_RENDERER.

## 3. Domovská obrazovka (výkonnostní baseline „před“)

- [ ] Zapnout Měřidlo výkonu (Nastavení → Výkon této TV) na „Menší“.
- [ ] 60 s pomalého scrollu řádky nahoru/dolů; zapsat fps a nejhorší snímek.
- [ ] 60 s rychlého scrollu + návraty; pozorovat trhané/zobrazené plakáty,
      případné artefakty šedých karet.
- [ ] Log `FPS=` okna: zapsat medián fps a `clr=` podíl (dominuje-li clr,
      je obrazovka GPU-fill bound, jak u záznamu D1 8825).
- [ ] Uložit baseline pro regresní bránu: vytvořit soubor `fps-cena` v datovém
      adresáři aplikace (scénáře poběží při dalším startu) a archivovat
      výstupní FPSBASE řádky; porovnání přes `bash tests/fps_gate.sh`.

## 4. Změna fork­u (partida legada)

- [ ] Restart aplikace s efekty = Automatico: ověřit, že prvních 30 s běží
      bez období 22–29 fps (porovnat s krokem 3 u buildu bez změny, pokud je
      k dispozici) a že log míry `[gpu-escada]`/`[gpu-nivel]` žebřík drží.
- [ ] Dlouhý běh (≥10 min): pokud GPU stupňů zvládne, žebřík má sám vystoupat
      na stupeň 1/0 (10 rychlých reportů) — kvalita efektů se vrátí.
- [ ] Ruční přepnutí efektů na Plné/Light/Minimal a zpět na Automatico:
      partida legada se aplikuje jen u Automatico.

## 4b. V1.1: klidový strop a latence (jen build z feature/v1-1-deep-performance)

- [ ] Nechat domovskou obrazovku 10 s bez stisku: FPS okno má klesnout
      k ~20 fps (klidový strop 50 ms), obraz hodiny/akta zůstávají správné.
- [ ] Po klidu stisknout šipku: reakce okamžitá (bez znatelného zpoždění),
      FPS se vrací k plné kadenci; opakovat 5×.
- [ ] Log `[lat]`: po probuzení max latence nemá být vyšší než při běžné
      navigaci; zapsat hodnoty před/po (V1 vs V1.1), jsou-li k dispozici
      oba buildy.
- [ ] Během přehrávání/trailera strop neplatí (FPS plné, bez trhání titulků).

## 5. Funkční regrese (musí zůstat beze změny)

- [ ] Pokračovat ve sledování + pozice přehrávání po restartu.
- [ ] AIOStreams: streamy se načtou, řazení preferencí jazyka zachováno,
      výběr zdroje bez zbytečného čekání; debrid zdroje hrají.
- [ ] Přehrát film (1080p i 4K zdroj dle nabídky): nativní HW decode, titulky
      (včetně ASS v MKV), volba audio stopy, seek, resume.
- [ ] Přepnutí epizody u seriálu, návrat na domovskou obrazovku.
- [ ] Hledání, knihovna, nastavení (ukládání preferencí-subtitle/audio).
- [ ] Opakovaně otevírat/zavírat detail titulu (10×) — bez rostoucí spotřeby
      paměti v logu `[mem]`; žádný pád/zamrznutí.
- [ ] Zpět tlačítko dál naviguje správně (system back).

## 6. Dlouhodobá stabilita

- [ ] 30 min nepřetržité navigace + jedno přehrání; zapsat `[mem]` trend,
      `tex=` obsazenost a počet evikcí (`despejos=`) z FPS reportů.
- [ ] Restart TV (studený start) a opakovat bod 2/3 zběžně.

Výsledek zapsat do `docs/fork/OPTIMIZATION_REPORT.md` (sekce „Ověření na TV“).

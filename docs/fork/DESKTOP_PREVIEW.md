# Desktop preview pro vývoj UI bez TV (fork)

Upstream nástroj: `tools/linux.sh` — stejné C jádro, SDL2 okno, **bez videa**
(nativní přehrávač na desktopu není). Slouží k náhledům obrazovek (Home,
detail, streamy, nastavení), ne k ověření přehrávání ani výkonu TV.

## Linux / WSL2 (doporučeno)

```bash
sudo apt install build-essential pkg-config libsdl2-dev libsdl2-image-dev \
  libsdl2-ttf-dev libgles2-mesa-dev libegl1-mesa-dev zlib1g-dev
bash tools/linux.sh --build     # jen kompilace
bash tools/linux.sh --preview   # UI bez přihlášení, separátní datový adresář
bash tools/linux.sh             # build + běh (normální datový adresář)
```

Na Windows je potřeba WSL2 s Ubuntu (`wsl --install -d Ubuntu`), pak výše
uvedené příkazy uvnitř něj. Přímý Windows build (MSVC/MinGW) upstream
nepodporuje — nezkoušet.

## Ovládání a rozlišení

- Šipky + Enter navigují jako D-pad dálkového ovladače; Escape/Backspace =
  Zpět (v linux preview normováno na AC_BACK v main.c).
- Okno lze roztáhnout; UI je navrženo pro 1920×1080 canvas. Pro 4K náhled
  roztáhnout okno na 3840×2160 (drawable větší než canvas — layout škáluje
  dle `NV_TELA_W/H`, viz src/layout.h).
- Screenshoty: nástroje `tests/*_shot.sh` generují obrázky obrazovek
  (headless snímky z testů, např. `tests/home_layout.sh`). Nejsou to
  snímky z TV.

## Limity

- Žádné video (černé plochy místo přehrávače) — pro UI práci stačí;
  přehrávání ověřovat jen na TV.
- Přihlášení v `--preview` se přeskakuje, katalogy jsou upravené testovací
  data dle upstream nastavení preview.
- Výkon desktopu neříká nic o Samsung TV (jiná GPU, jiný SDL video driver).

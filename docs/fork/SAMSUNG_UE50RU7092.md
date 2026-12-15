# Samsung UE50RU7092 — profil cílového zařízení

## Co je potvrzeno (upstreamem na reálných TV téže třídy)

- Balíček pro roky 2018–2020 / Tizen 4.0–5.5 je **NuvioTpk40.tpk**
  (TVGLApplication host, lib načtená přes memfd/ELF z paměti).
- Instalace přes Apps2Samsung s veřejným (Public) certifikátem; balíček je
  dodáván **nepodepsaný** a **nesmí** deklarovat privilegium `drminfo`
  (jinak část TV odmítne instalaci chybou 118014).
- Třída 2019: MemTotal ≈ 1108 MB, GPU hlásí Mali-TDVX (registro D1 8825:
  „Tizen 5.0 de 2019, 1108 MB, Mali-TDVX | OpenGL ES 3.2 r11p0, 1920x1080“).
- Rozpočet textur pro tuto třídu: 64 MB (strop 96 MB), hero 1280 px,
  2 aktivní síťová vlákna pro artwork. Viz `perfiltv.c` (PTV_TPK <1200 MB).

## Co je předpoklad (ověřit na konkrétní TV)

- Že právě tahle UE50RU7092 hlásí Mali-TDVX (řetězec `GL_RENDERER`) a
  MemTotal v pásmu <1200 MB. Postup ověření: log aplikace po prvním startu —
  řádky `[gl] GL_RENDERER=...`, `[gl] janela: ... | TV ... / Tizen ...`,
  `[perfil] tpk mem=...MB ... -> tex=...MB fios=... heroi=...` a nový řádek
  `[gpu-nivel] Samsung legado: ...` při zapnutí partida legada.
- Že UI drawable je 1920×1080 (4K panel, ale GL povrch typicky 1080p).

Vše ostatní (přesné CPU/GPU modely, takt, velikost VRAM) se **nedohaduje** —
rozhoduje runtime detekce v kódu, ne název modelu. Proto fork nedefinuje
žádný model-specifický hack; podmínka `ptv_partida_legado` je „PTV_TPK a
slabá GPU dle GL_RENDERER“.

## Instalace a aktualizace

1. Z CI artefaktu (workflow „TPK40 Legacy (fork)“) stáhnout
   `Nuvio-<verze>-NuvioTpk40.tpk` + `build-info.txt` (obsahuje SHA-256).
2. Nainstalovat přes Apps2Samsung (podepíše per-DUID). Developer mode na TV
   musí být povolen dle návodu Apps2Samsung.
3. Aktualizace v aplikaci: stahuje `libnuvio-<verze>-tpk40-arm.so` (vlastní
   větev pod `NV_TPK40`) — nikdy ne běžnou `libnuvio.so`, ELF loader by ji
   odmítl (TLS). Artefakty release musí obě .so obsahovat; `tools/tpk.sh`
   je generuje a kontroluje.
4. Data uživatele (účet Nuvio, historie, doplňky, nastavení) žijí v datovém
   adresáři aplikace; fork nemění ID balíčku ani úložiště, takže upgrade
   přes stejný balíček data zachovává. Instalace vedle upstream verze se
   **nedoporučuje** (stejné ID balíčku = jedna instalace).

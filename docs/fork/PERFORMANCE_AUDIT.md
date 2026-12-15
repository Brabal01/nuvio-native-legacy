# Audit výkonu — Samsung Tizen 5.0 / 2019 (třída UE50RU7092)

Stav upstreamu na bázi `cfff24c5f` je už silně optimalizovaný. Níže je jen to,
co bylo ověřeno v kódu a v upstreamem změřených záznamech na reálných TV.
Špekulativní optimalizace se nedělaly.

## Co už upstream měří a používá (neměnit bez důkazu)

- **Adaptivní GPU žebřík** (`gpunivel.c`): stupně 0–4 (plné sklo → Performance
  sklo → bez frost → redukované animace → sklo vyp). Každý stupeň musí prokázat
  zisk ≥10 % a ≥3 fps ve 3 po sobě jdoucích 3s oknech, jinak se vrátí.
  `foscoVetado` (frost škodí) se ukládá na disk per GPU/driver/firmware klíč.
- **Rozpočty dle RAM** (`perfiltv.c`, větev PTV_TPK): <1200 MB → textura 64 MB,
  strop 96 MB, 2 aktivní síťová vlákna, hero strop 1280 px. Slabá GPU
  (Mali-T*) drží hero na 1280 i při větší RAM.
- **Obrazový pipeline**: decode mimo kreslicí vlákno, upload max 3/snímek,
  velikost textury dle skutečné zobrazované šířky, lookahead prefetch,
  rušení zastaralých požadavků, odmítnutí stahování mimo okno při scrollu.
- **Pomocné nástroje**: `desempenho` overlay (výchozí vypnut), `diagnostico`
  (~1 min měření + anonymní report), `fpscena` + `fps_gate.sh` regresní
  brána p95 mezi běhy na téže TV, `perftv` agregace.

## Naměřené úzké hrdlo třídy 2019 (upstream záznam D1 8825)

Tizen 5.0 (2019), 1108 MB RAM, Mali-TDVX, 1920×1080 drawable: prázdná obrazovka
60 fps; plná domovská obrazovka **22–29 fps**, ~45 trhanců/okno. Nejhorší snímek:
`pior=68ms | ev=0 bomb=0 upd=0.2 clr=62.0 des=5.1 swap=0.8` — čas jde skoro celý
do `glClear`, tj. GPU nestíhá dokončit předchozí snímek (fill-bound hypotéza
upstreamu, označená jako hypotéza, ne důkaz). CPU předkládá snímek za 2–5 ms.

Důsledek: u této třídy nejde o CPU práci na hlavním vlákně, ale o **množství
pixelů skla/blurů na snímek**. Proto je správný řetězec opatření přesně ten,
který upstream žebřík používá (méně frost/skla), jen je pomalý: start na stupni 0
při každém bootu znamená desítky sekund trhání, než žebřík sestoupí.

## Změna fork­u: „partida legada“ (Samsung legacy start)

Pro **.tpk + slabá GPU + režim Automatico** startuje žebřík na stupni 2
(skl­o Performance + frost vypnuto) místo 0. Implementace:
`ptv_partida_legado(renderer)` v `perfiltv.c` (čistá aritmetika, test),
`partida_legado()` v `gpunivel.c` ve třech automatických startech
(boot, návrat k Automatico v nastavení, přechod na 1080p target).
Zotavení zůstává upstream cestou (10 rychlých reportů = stupeň nahoru;
`foscoVetado` blokuje návrat frost). Ruční volba efektů a ostatní platformy
se nemění. Očekávaný (nikoli změřený na cílové TV) přínos: odstranění
každobootového období 22–29 fps; potvrzení vyžaduje log z TV, viz
TV_TEST_CHECKLIST.md.

## Co se vědomě nezměnilo

- Hlavní smyčka kreslí každý snímek (hodiny, rotace hera, animace). Idle-skip
  by zasáhl celou smyčku a bez TV nelze ověřit; riziko > přínos.
- Rozlišení UI (1080p drawable, volitelných 720p/1080p target) — ponecháno na
  uživateli a adaptivní cestě 4K→1080p. Žádný vynucený downscale.
- Počty vláken (2 decode + 2 aktivní síť) — upstream tabulka dle RAM; změna
  bez měření na TV by byla spekulace.
- Nativní přehrávač a jeho buffering — nedotčeno; žádný softwarový decode.

## Známá rizika / otevřené body

- Účinnost stupně 2 na konkrétní UE50RU7092 není změřena (viz checklist).
- Označení „slabá GPU“ stojí na řetězci `GL_RENDERER` (Mali-T*/Mali-4*);
  je nutné potvrdit logem `[gl] GL_RENDERER=...` z cílové TV.

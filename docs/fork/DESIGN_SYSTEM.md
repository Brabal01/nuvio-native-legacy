# Design system fork­u (V2)

Jeden zdroj pravdy pro vizuální tokeny fork­u: `src/theme2.h` (čistá
aritmetika, test `tests/theme2.sh`). Renderer se nepřepisuje — tokeny se
spotřebovávají na existujících místech.

| Token | Classic (upstream) | Modern (fork) | Použití dnes |
|---|---|---|---|
| `fundo` | 0.051 šedá | 0.031/0.039/0.055 uhlově modrá | cíl v corviva (`fundo_base` v `corviva.c`, V2.1) — barva pozadí všech obrazovek vč. ramp hera/detailu |
| `superficie` | 0.173 (#2C2C2C) | 0.086/0.098/0.122 | token pro karty bez artu (další krok V2.1) |
| `acento` | 1.0 bílá | 0.35/0.65/1.0 modrá | token pro fokus/selekci (V2.1) |
| `texto/texto2` | 1.0 / 0.75 | 0.95–0.98 / 0.62–0.70 | tokeny pro typografii (V2.1; velikosti žijí v layout.h) |
| `focoRaio` | 16 | 24 | token pro rádius fokusu (V2.1) |

Aktivace: Nastavení > Aparência > „Tema da interface (fork)“ (Classico/
Moderno, `forkTemaLocal`, jen tato TV), aplikováno okamžitě. Recovery:
soubor `fork-tema.txt` s `moderno`/`classico` v datové složce má při
startu přednost (inicializace v `ajustes_dir()`/`ajustes_iniciar()` přes
`tema2_iniciar()` — stejná cesta pro appku, desktop preview i shot
harnessy); smazání souboru ho vrací Nastavení. Modern nastaví **runtime
override** layoutu Dinamica bez zápisu do `AJ_HOME_LAYOUT`; Classic
vrátí uloženou volbu. Bez obojího Classic.

Co tokeny **nedělají**: žádné nové blurry, žádné fullscreen vrstvy navíc,
žádný vliv na rozlišení videa. Moderní vzhled stojí na upstream
Dinamica layoutu + hlubším pozadí, ne na drahých efektech.

Parser je od V2.1 exaktní (`moderno`/`classico` celé, po oříznutí
bílých znaků na okrajích) — viz `src/theme2.h`, test `tests/theme2.sh`.

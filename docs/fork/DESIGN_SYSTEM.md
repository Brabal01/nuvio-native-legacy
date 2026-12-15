# Design system fork­u (V2)

Jeden zdroj pravdy pro vizuální tokeny fork­u: `src/theme2.h` (čistá
aritmetika, test `tests/theme2.sh`). Renderer se nepřepisuje — tokeny se
spotřebovávají na existujících místech.

| Token | Classic (upstream) | Modern (fork) | Použití dnes |
|---|---|---|---|
| `fundo` | 0.051 šedá | 0.031/0.039/0.055 uhlově modrá | blend `nv_cor_fundo_viva` v main.c (barva pozadí všech obrazovek vč. ramp hera/detailu) |
| `superficie` | 0.173 (#2C2C2C) | 0.086/0.098/0.122 | token pro karty bez artu (další krok V2.1) |
| `acento` | 1.0 bílá | 0.35/0.65/1.0 modrá | token pro fokus/selekci (V2.1) |
| `texto/texto2` | 1.0 / 0.75 | 0.95–0.98 / 0.62–0.70 | tokeny pro typografii (V2.1; velikosti žijí v layout.h) |
| `focoRaio` | 16 | 24 | token pro rádius fokusu (V2.1) |

Aktivace: soubor `fork-tema.txt` v datové složce aplikace s obsahem
`moderno` (případně `classico` pro návrat). Při startu main.c nastaví
layout Dinamica (Apple-TV styl, už existující upstream režim
`HOME_LAYOUT_DINAMICA`) a blenduje pozadí. Bez souboru se nic nemění;
uživatelské volby v Nastavení zůstávají nedotčené, dokud soubor existuje.

Co tokeny **nedělají**: žádné nové blurry, žádné fullscreen vrstvy navíc,
žádný vliv na rozlišení videa. Moderní vzhled stojí na upstream
Dinamica layoutu + hlubším pozadí, ne na drahých efektech.

Screenshot srovnání Classic/Modern zatím nejde vyrobit: shot harnessy
neprocházejí main.c, kde se theme aplikuje. Blokátor je zdokumentovaný
v UI preview workflow; řešení (aplikovat theme v corviva.c) je V2.1.

# Funkční matice: co už upstream má vs. co chybí (V1.2 audit)

Ověřeno v kódu na bázi 2.0.8. „Upstream má“ = nedělat znovu ve fork­u.

| Vlastnost | Stav upstream | Poznámka / riziko |
|---|---|---|
| České preference audia/titulků | Má (preferovaný jazyk titulků/audia, auto-zapnutí) | CS-first jako výchozí by měnilo chování; jen volitelný přepínač, nízká složitost |
| Chytrý výběr zdroje | Má (Best/First source, paralelní ověření, debrid) | Neměnit pořadí bez nastavení |
| Preferovaná kvalita/kodek | Částečně (autoplay cíle, kvalita traileru) | Plný picker je V2 práce |
| Auto next episode / Up Next | Má | — |
| Skip intro/recap | Má (kapitoly MKV + TheIntroDB) | — |
| Vlastní pořadí katalogů na home | Má (pořadí addons/katalogů z účtu) | — |
| Skrytí řádků katalogů | Částečně (viditelnost kolekcí) | Plné skrývání řádků chybí; střední složitost |
| Vlastní velikost plakátů | Nemá (velikost dle layoutu) | Dotýká se cache arche; dopad na výkon nutno měřit |
| Vylepšené Continue Watching | Má (řádek + pozice + sync) | CW ikony/tituly už upstream řešil |
| Rychlá nastavení přehrávání | Má (OSD: audio/titulky/styl) | — |
| Pokročilé titulky | Má (velikost/styl/jazyk, ASS přes libass) | — |
| Lepší vyhledávání | Má (debounce, více zdrojů, hlas v .tpk 6+) | Tpk40 hlas nemá (UPSTREAM limit) |
| Personalizované motivy | Má témata (vč. Textura/imersivní) | Centrální theme tokeny pro V2 viz ROADMAP |

## V2 doporučení (pořadí dle hodnoty/rizika)

1. CS-first volba (přepínač v nastavení) — malá změna, nulový dopad na výkon.
2. Plné skrývání řádků home — používá existující viditelnost kolekcí.
3. Vlastní UI (Apple-TV-like) — samostatný projekt na desktop preview
   (DESKTOP_PREVIEW.md), teprve pak port na výkonnostní omezení Tpk40.

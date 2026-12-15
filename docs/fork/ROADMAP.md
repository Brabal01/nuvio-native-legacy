# Roadmap (po V1)

Fáze V1 (tato větev): důkladný audit + partida legada + CI pro NuvioTpk40 +
host benchmarky + dokumentace. Níže jen položky, které **ne**duplikují něco,
co upstream už má (ověřeno v kódu).

## Už existuje upstream (nedělat znovu)

- Adaptivní GPU žebřík, rozpočty dle RAM, diagnostika TV, měřidlo výkonu,
  regresní brána fps-cena, lookahead prefetch a rušení artworku,
  auto-aktualizace přes .so přílohy, režimy efektů/rozlišení/kvality obrazu
  v nastavení, Continue Watching, profily, AIOStreams/addony, nativní
  přehrávač včetně ASS titulků a skip intra.

## V2 kandidáti (vyžadují měření na TV, ne spekulaci)

1. **Vyhodnotit partida legada na cílové TV** a podle logů dolaďit cílový
   stupeň (2 vs 1) — data z checklistu rozhodnou, ne host čísla.
2. **Idle vykreslování**: hlavní smyčka dnes kreslí každý snímek. Až s TV
   daty případně přeskočit redraw při statické obrazovce (pozor: hodiny,
   rotace hera, animace).
3. **České preference audio/titulků jako výchozí pořadí** — jen jako volitelné
   nastavení; upstream už jazyky preferencí má, neměnit výchozí řazení
   streamů bez explicitního přepínače.
4. **Rychlejší přepínání epizod** — profilovat přes `perftv`/logy přehrávače
   na TV; žádné spekulativní změny bufferingu.
5. **Rozšířit CI host testy** o portovatelné upstream testy (postupný port
   mac-only skriptů na Linux), případně statickou analýzu (clang-tidy)
   jako neblokující report.
6. **Podepsaný interní build** pro jednodušší instalaci bez Apps2Samsung —
   jen je-li k dispozici certifikát; výchozí distribuce zůstává unsigned.

## Není v plánu

- Vlastní UI redesign, serverové závislosti, placené služby, softwarový
  video decode, vynucené snížení kvality videa.

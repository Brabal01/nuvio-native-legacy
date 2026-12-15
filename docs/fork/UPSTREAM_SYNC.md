# Synchronizace s upstreamem

Repozitář fork­u: `origin` = Brabal01/nuvio-native-legacy.
Upstream (`iqui27/nuvio-native-legacy`) v této lokální kopii **není**
nastaven jako remote — přidat jednorázově:

```bash
git remote add upstream https://github.com/iqui27/nuvio-native-legacy.git
git fetch upstream
```

## Postup pro nový upstream release

1. Vytvořit integrační větev z `feature/v1-foundation`:
   `git checkout -b sync/<datum>-<verze>`.
2. `git merge upstream/master` (merge, ne rebase — fork historie zůstává
   čitelná; upřednostňovat merge commit).
3. Konflikty řešit přednostně na straně upstreamu; fork­ové změny jsou
   záměrně malé a umístěné tak, aby konflikty vznikaly málo:
   - `perfiltv.h/.c`: jedna nová funkce + komentář.
   - `gpunivel.c`: jeden helper `partida_legado()` + tři volání.
   - `tests/ptv_legado.*`, `tools/bench/`, `docs/fork/`,
     `.github/workflows/tpk40-legacy.yml`: vše nové, bez kolizí.
4. Po mergi znovu spustit: `bash tests/ptv_legado.sh`, `bash tests/perf_tv.sh`
   a CI build NuvioTpk40. Zkontrolovat, že `tests/gpunivel*.sh` (žebřík,
   macOS) stále odpovídají chování `gpunivel.c` — partida legada je za
   `NV_TPK`+slabá GPU, upstream testy ji nevidí a nesmí se rozbít.
5. **Nikdy** nepřebíjet ručně `tools/tpk.sh`/build infrastrukturu upstreamu;
   CI fork­u ji jen volá s env proměnnými.

## Větev a PR

- Vše na `feature/v1-foundation`; nikdy přímo na `master`.
- Změny držet v malých commitech dle oblastí: `feat(gpu):`, `ci(tpk40):`,
  `docs(fork):`.

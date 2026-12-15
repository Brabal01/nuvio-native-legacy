# Dokumentace fork­u Brabal01 (V1, feature/v1-foundation)

Cíl: Nuvio Native Legacy optimalizované pro Samsung UE50RU7092
(Tizen 5.0, 2019 → balíček NuvioTpk40), bez ztráty funkcí, účtu ani dat.

- [ARCHITECTURE.md](ARCHITECTURE.md) — tok vykreslování a rozsah změn fork­u
- [PERFORMANCE_AUDIT.md](PERFORMANCE_AUDIT.md) — co už upstream řeší, kde je úzké hrdlo, co fork mění
- [BASELINE.md](BASELINE.md) — host benchmarky (rotulované) a TV baseline k naměření
- [SAMSUNG_UE50RU7092.md](SAMSUNG_UE50RU7092.md) — potvrzené vs. předpokládané vlastnosti TV, instalace
- [BUILD_GUIDE.md](BUILD_GUIDE.md) — CI build a lokální build NuvioTpk40
- [TV_TEST_CHECKLIST.md](TV_TEST_CHECKLIST.md) — povinné ověření na fyzické TV
- [UPSTREAM_SYNC.md](UPSTREAM_SYNC.md) — postup slučování budoucích upstream releasů
- [ROADMAP.md](ROADMAP.md) — V2 kandidáti (jen s TV daty)
- [OPTIMIZATION_REPORT.md](OPTIMIZATION_REPORT.md) — shrnutí V1

CI: workflow „TPK40 Legacy (fork)“ staví pouze `NuvioTpk40` (unsigned,
podepisuje Apps2Samsung per-DUID).

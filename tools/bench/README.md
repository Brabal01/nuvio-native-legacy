# Host benchmarks (fork)

Micro-benchmarks das decisões puras de `src/perfiltv.c`, compilados e
executados **no host de desenvolvimento**. Servem para regressão entre builds
(o CI publica o relatório como artefato), **não** medem a televisão.

Os números da Samsung UE50RU7092 só existem no log dela: linhas `[gl]`,
`[perfil]`, `[gpu-nivel]`, `[gpu-escada]` e `FPS=` (janelas de 3 s) em
`data/tpk-etapas.txt`/log da sessão. Ver `docs/fork/BASELINE.md`.

```bash
cc -std=c11 -O2 -Wall -Wextra -Isrc -DNV_TPK \
  src/perfiltv.c tools/bench/bench_ptv.c -o bench_ptv
./bench_ptv 200000
```

Saída: uma linha JSON por métrica, valor em ns/op no host.

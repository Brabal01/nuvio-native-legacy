#!/bin/bash
# Partida legada Samsung (fork): ptv_partida_legado so vale no .tpk com GPU
# fraca. Compila perfiltv.c com -DNV_TPK (plataforma reconhecida) e exercita
# o predicado sem SDL nem GL. Portatil: Linux, macOS e Windows (Git Bash).
set -eu
cd "$(dirname "$0")/.."
out="${TMPDIR:-/tmp}/nuvio-ptv-legado-teste"
cc -std=c11 -Wall -Wextra -Werror -O1 -g -Isrc -DNV_TPK \
  src/perfiltv.c tests/ptv_legado.c -o "$out"
"$out"

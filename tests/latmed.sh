#!/bin/bash
# Medidor de latencia de tecla (fork): regra pura de src/latmed.h, sem SDL.
# Portatil: Linux, macOS e Windows (Git Bash).
set -eu
cd "$(dirname "$0")/.."
out="${TMPDIR:-/tmp}/nuvio-latmed-teste"
cc -std=c11 -Wall -Wextra -Werror -O1 -g -Isrc tests/latmed.c -o "$out"
"$out"

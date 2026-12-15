#!/bin/bash
# Design tokens do fork (V2): regra pura de src/theme2.h, sem SDL/GL.
# Portatil: Linux, macOS e Windows (Git Bash).
set -eu
cd "$(dirname "$0")/.."
out="${TMPDIR:-/tmp}/nuvio-theme2-teste"
cc -std=c11 -Wall -Wextra -Werror -O1 -g -Isrc tests/theme2.c -o "$out"
"$out"

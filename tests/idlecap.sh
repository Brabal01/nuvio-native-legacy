#!/bin/bash
# Teto de quadros em ocioso (fork): regra pura de src/idlecap.h, sem SDL/GL.
# Portatil: Linux, macOS e Windows (Git Bash).
set -eu
cd "$(dirname "$0")/.."
out="${TMPDIR:-/tmp}/nuvio-idlecap-teste"
cc -std=c11 -Wall -Wextra -Werror -O1 -g -Isrc tests/idlecap.c -o "$out"
"$out"

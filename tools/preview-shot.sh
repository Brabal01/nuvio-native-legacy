#!/bin/bash
# FORK V2: compila um tests/*_shot.c do upstream com flags Linux e roda sob
# Xvfb, salvando os PNGs que o proprio harness gera (nenhum mockup: e o
# renderer do app, SDL+GL, com fixtures locais do shot).
#
# Os scripts tests/*_shot.sh originais sao macOS (-framework OpenGL,
# /opt/homebrew). Este script e o equivalente Linux, usado pelo workflow
# ui-preview.yml. Uso:
#   bash tools/preview-shot.sh ajustes_shot /tmp/prefixo
# O segundo argumento e o PREFIXO que o harness usa (ex.: /tmp/ajustes ->
# /tmp/ajustes-settings.png), igual ao uso upstream.
# PREVIEW_EXTRA_CFLAGS=-DAJUSTES_TESTE para o ajustes_shot.
#
# V2.1: log do harness vai para <prefixo>.log (asserts aparecem no CI) e o
# GL e forcado em software (llvmpipe) para o Xvfb nao depender de GPU.
set -eu
set -o pipefail
cd "$(dirname "$0")/.."
nome="${1:?uso: preview-shot.sh <nome_sem_extensao> <prefixo_saida>}"
prefixo="${2:?uso: preview-shot.sh <nome_sem_extensao> <prefixo_saida>}"
mkdir -p "$(dirname "$prefixo")"
tmp="$(mktemp -d "${TMPDIR:-/tmp}/nuvio-preview-XXXXXX")"
trap 'rm -rf "$tmp"' EXIT
sources=()
for source in src/*.c src/dts/*.c; do
  [ "$source" = "src/main.c" ] && continue
  sources+=("$source")
done
# NV_DESKTOP_GL: os harnesses pedem contexto desktop GL 2.1; sem isto os
# shaders compilam como GLES e gfx_iniciar falha (V2.2, ver gl_compat.h).
cc "${sources[@]}" "tests/${nome}.c" -Isrc -o "$tmp/shot" -O1 -g \
  -DNV_DESKTOP_GL ${PREVIEW_EXTRA_CFLAGS:-} \
  $(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf) \
  -lGL -lz -lm -ldl -pthread \
  -Wno-deprecated-declarations -Wno-macro-redefined
log="${prefixo}.log"
timeout 300 xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 "$tmp/shot" "$prefixo" 2>&1 | tee "$log"
echo "preview: log em $log; PNGs:"
ls -la "$(dirname "$prefixo")"/"$(basename "$prefixo")"* 2>/dev/null || true

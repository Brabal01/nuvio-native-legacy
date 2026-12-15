#!/bin/bash
# FORK V2: compila um tests/*_shot.c do upstream com flags Linux e roda sob
# Xvfb, salvando os PNGs que o proprio harness gera (nenhum mockup: e o
# renderer do app, SDL+GL, com fixtures locais do shot).
#
# Os scripts tests/*_shot.sh originais sao macOS (-framework OpenGL,
# /opt/homebrew). Este script e o equivalente Linux, usado pelo workflow
# ui-preview.yml. Uso:
#   bash tools/preview-shot.sh ajustes_shot /tmp/saida
#   PREVIEW_EXTRA_CFLAGS=-DAJUSTES_TESTE bash tools/preview-shot.sh ajustes_shot /tmp/saida
set -eu
cd "$(dirname "$0")/.."
nome="${1:?uso: preview-shot.sh <nome_sem_extensao> <pasta_saida>}"
saida="${2:?uso: preview-shot.sh <nome_sem_extensao> <pasta_saida>}"
mkdir -p "$saida"
tmp="$(mktemp -d "${TMPDIR:-/tmp}/nuvio-preview-XXXXXX")"
trap 'rm -rf "$tmp"' EXIT
sources=()
for source in src/*.c src/dts/*.c; do
  [ "$source" = "src/main.c" ] && continue
  sources+=("$source")
done
cc "${sources[@]}" "tests/${nome}.c" -Isrc -o "$tmp/shot" -O1 -g \
  ${PREVIEW_EXTRA_CFLAGS:-} \
  $(pkg-config --cflags --libs sdl2 SDL2_image SDL2_ttf) \
  -lGL -lz -lm -ldl -pthread \
  -Wno-deprecated-declarations -Wno-macro-redefined
xvfb-run -a "$tmp/shot" "$saida"
echo "preview: PNGs em $saida"
ls -la "$saida"

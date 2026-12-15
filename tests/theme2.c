// DESIGN TOKENS DO FORK (V2): parse do fork-tema.txt + limites dos temas.
// Classic tem de ser exatamente o fundo de sempre (0,051); Modern fica num
// intervalo escuro e coerente. Sem SDL.
#include "theme2.h"
#include <assert.h>
#include <stdio.h>

static int canal_ok(float v) { return v >= 0.0f && v <= 1.0f; }

int main(void) {
  Tema2 t;
  int i;

  assert(tema2_ler_arquivo(NULL) == -1);
  assert(tema2_ler_arquivo("") == -1);
  assert(tema2_ler_arquivo("moderno") == TEMA2_MODERNO);
  assert(tema2_ler_arquivo("moderno\n") == TEMA2_MODERNO);
  assert(tema2_ler_arquivo("  moderno") == TEMA2_MODERNO);
  assert(tema2_ler_arquivo("classico") == TEMA2_CLASSICO);
  assert(tema2_ler_arquivo("qualquer outra coisa") == -1);
  // V2.1: casamento exato — prefixo ou sufixo inesperado nao vale.
  assert(tema2_ler_arquivo("modern") == -1);
  assert(tema2_ler_arquivo("modernoX") == -1);
  assert(tema2_ler_arquivo("moderno extra") == -1);
  assert(tema2_ler_arquivo("clas") == -1);
  assert(tema2_ler_arquivo("MODERNO") == -1);
  assert(tema2_ler_arquivo("  moderno  \n") == TEMA2_MODERNO);
  assert(tema2_ler_arquivo("classico\r\n") == TEMA2_CLASSICO);

  tema2_obter(TEMA2_CLASSICO, &t);
  for (i = 0; i < 3; i++) {
    assert(t.fundo[i] == 0.051f);       // o fundo de sempre, sem mudanca
    assert(t.superficie[i] == 0.173f);  // #2C2C2C do esqueleto
    assert(canal_ok(t.acento[i]) && canal_ok(t.texto[i]) && canal_ok(t.texto2[i]));
  }
  assert(t.focoRaio == 16.0f);

  tema2_obter(TEMA2_MODERNO, &t);
  for (i = 0; i < 3; i++) {
    assert(canal_ok(t.fundo[i]) && canal_ok(t.superficie[i]));
    assert(canal_ok(t.acento[i]) && canal_ok(t.texto[i]) && canal_ok(t.texto2[i]));
    assert(t.fundo[0] < 0.051f && t.fundo[1] < 0.051f); // mais profundo (azul pode passar)
  }
  assert(t.focoRaio > 16.0f);

  // Modo invalido cai no Classic (nunca num tema meio-montado).
  tema2_obter(99, &t);
  assert(t.fundo[0] == 0.051f);
  tema2_obter(-3, &t);
  assert(t.fundo[0] == 0.051f);

  // Fator de poster (V2.4): faixa valida e fallback ao Padrao.
  assert(tema2_poster_fator(0) == 0.85f);
  assert(tema2_poster_fator(1) == 1.0f);
  assert(tema2_poster_fator(2) == 1.18f);
  assert(tema2_poster_fator(-1) == 1.0f);
  assert(tema2_poster_fator(99) == 1.0f);

  printf("theme2: OK\n");
  return 0;
}

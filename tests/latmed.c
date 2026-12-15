// MEDIDOR DE LATENCIA (fork): anel limitado + percentis, sem SDL.
// Deterministico: conjunto fixo 1..100 ms e casos de borda do indice.
#include "latmed.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
  LatMed m;
  int i;
  memset(&m, 0, sizeof m);

  // Vazio: percentis zeram, indice invalido.
  assert(latmed_percentil(&m, 50) == 0);
  assert(latmed_indice(0, 50) == -1);

  // Indices: ceil(p*n/100)-1 limitado a n-1.
  assert(latmed_indice(1, 50) == 0);
  assert(latmed_indice(1, 100) == 0);
  assert(latmed_indice(10, 50) == 4);
  assert(latmed_indice(10, 95) == 9);
  assert(latmed_indice(100, 50) == 49);
  assert(latmed_indice(100, 95) == 94);
  assert(latmed_indice(100, 99) == 98);
  assert(latmed_indice(100, 100) == 99);
  assert(latmed_indice(100, 0) == 0);     // pct <1 vira 1
  assert(latmed_indice(100, 250) == 99);  // pct >100 vira 100

  // Uma amostra so: todos os percentis sao ela.
  latmed_add(&m, 17u);
  assert(latmed_percentil(&m, 50) == 17u);
  assert(latmed_percentil(&m, 99) == 17u);

  // 1..100 ms fora de ordem (inverso): p50=50, p95=95, p99=99, max=100.
  latmed_zerar(&m);
  for (i = 100; i >= 1; i--) latmed_add(&m, (unsigned)i);
  assert(m.n == 100);
  assert(latmed_percentil(&m, 50) == 50u);
  assert(latmed_percentil(&m, 95) == 95u);
  assert(latmed_percentil(&m, 99) == 99u);
  assert(latmed_maximo(&m) == 100u);

  // Anel cheio sobrescreve as antigas sem passar do teto.
  latmed_zerar(&m);
  for (i = 0; i < NV_LATMED_MAX + 44; i++) latmed_add(&m, (unsigned)(i % 7));
  assert(m.n == NV_LATMED_MAX);
  assert(latmed_maximo(&m) == 6u);

  printf("latmed: OK\n");
  return 0;
}

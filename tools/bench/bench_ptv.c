// HOST MICRO-BENCHMARK das decisoes puras de perfiltv.c (fork, nao e do
// upstream). Mede o custo das funcoes que rodam no arranque e por quadro so
// no HOST de desenvolvimento: NAO mede a TV. Os numeros da Samsung
// UE50RU7092 so existem no log dela ([gpu-nivel], [perfil], FPS= de 3 s).
//
// Uso: cc -O2 -Isrc -DNV_TPK src/perfiltv.c tools/bench/bench_ptv.c -o bench
//      ./bench [iteracoes]
#include "perfiltv.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double agora_ms(void) {
  struct timespec ts;
  timespec_get(&ts, TIME_UTC);
  return ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6;
}

int main(int argc, char **argv) {
  long n = argc > 1 ? atol(argv[1]) : 200000;
  volatile long sink = 0;
  double t0, dt;
  PtvPerfil pf;
  const PtvMedida a = { .artesMs = 1800, .prontas = 40, .falhas = 0, .piorQuadroMs = 40, .despejosQuentes = 0 };
  const PtvMedida b = { .artesMs = 1500, .prontas = 40, .falhas = 0, .piorQuadroMs = 38, .despejosQuentes = 0 };
  const PtvPerfil pa = { 64, 2, 1280 }, pc = { 96, 2, 1280 };
  // Cabecalho PNG minimo com dimensoes (1920x1080) para ptv_dimensoes.
  unsigned char png[32] = { 0x89, 'P', 'N', 'G', 0x0d, 0x0a, 0x1a, 0x0a };
  int w = 0, h = 0;
  long i;

  png[18] = 0x07; png[19] = 0x80; // 1920 = 0x00000780 (big-endian)
  png[22] = 0x04; png[23] = 0x38; // 1080 = 0x00000438

  printf("{\"bench\":\"host-only\",\"plataforma\":\"%s\",\"iter\":%ld}\n",
         ptv_plataforma_nome(ptv_plataforma()), n);

  t0 = agora_ms();
  for (i = 0; i < n; i++) ptv_padrao(PTV_TPK, 1108, &pf);
  dt = agora_ms() - t0;
  sink += pf.texMb;
  printf("{\"ptv_padrao_tpk_1108mb\":%.4f}\n", dt * 1e6 / (double)n);

  t0 = agora_ms();
  for (i = 0; i < n; i++) sink += ptv_decidir(&pa, &pc, &a, &b, 0, NULL);
  dt = agora_ms() - t0;
  printf("{\"ptv_decidir\":%.4f}\n", dt * 1e6 / (double)n);

  t0 = agora_ms();
  for (i = 0; i < n; i++) sink += ptv_dimensoes(png, sizeof png, &w, &h);
  dt = agora_ms() - t0;
  printf("{\"ptv_dimensoes_png_1920x1080\":%.4f,\"w\":%d,\"h\":%d}\n",
         dt * 1e6 / (double)n, w, h);

  t0 = agora_ms();
  for (i = 0; i < n; i++) sink += ptv_partida_legado("Mali-TDVX");
  dt = agora_ms() - t0;
  printf("{\"ptv_partida_legado_mali_tdvx\":%.4f}\n", dt * 1e6 / (double)n);

  printf("{\"sink\":%ld,\"unidade\":\"ns/op (valores sao do host, nao da TV)\"}\n", (long)sink);
  return 0;
}

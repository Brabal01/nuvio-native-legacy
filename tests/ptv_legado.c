// PARTIDA LEGADO SAMSUNG (fork feature/v1-foundation): o predicado que faz o
// gpunivel.c comecar a escada automatica no degrau 2 em vez do 0.
//
// Vale SO para o .tpk com GPU fraca: este teste compila com -DNV_TPK, que e o
// que ptv_plataforma() reconhece como PTV_TPK. Os casos de GPU forte/ausente
// tem de devolver 0 nas tres plataformas (a regra nao pode vazar para LG,
// WebAssembly ou Android). Sem SDL, sem GL: so a aritmetica de perfiltv.c.
#include "perfiltv.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  PtvPerfil pf;

  // A classe da UE50RU7092 (Samsung 2019, Tizen 5.0): Mali-TDVX e fraca.
  assert(ptv_partida_legado("Mali-TDVX | OpenGL ES 3.2 r11p0") == 1);
  assert(ptv_partida_legado("Mali-T720") == 1);
  // Utgard tambem e fraca (ptv_gpu_fraca) e entra na partida legada.
  assert(ptv_partida_legado("Mali-400 MP") == 1);
  assert(ptv_gpu_fraca("Mali-TDVX") == 1);

  // GPU que nao e das fracas: partida normal, do 0 como o upstream.
  assert(ptv_partida_legado("Mali-G52") == 0);
  assert(ptv_partida_legado("Mali-G310") == 0);
  assert(ptv_partida_legado("Adreno (TM) 640") == 0);
  assert(ptv_partida_legado("Apple M1") == 0);

  // Entradas degeneradas nao podem ligar a partida legada.
  assert(ptv_partida_legado(NULL) == 0);
  assert(ptv_partida_legado("") == 0);
  assert(ptv_partida_legado("?") == 0);

  // O perfil padrao da faixa de RAM medida no aparelho (1108 MB, registro
  // D1 8825): 64 MB de textura, heroi de 1280. Nada disto muda na partida
  // legada; e a ancora para nao regredir sem perceber.
  ptv_padrao(PTV_TPK, 1108, &pf);
  assert(pf.texMb == 64);
  assert(pf.heroiLarg == 1280);
  assert(pf.fiosRede == 2);

  printf("ptv_legado: OK\n");
  return 0;
}

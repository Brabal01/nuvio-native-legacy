// Estado do tema do fork (V2.1): caminho unico de inicializacao.
// ajustes_iniciar() chama tema2_iniciar(); daqui valem o app real
// (main.c), o preview desktop e os harnesses *_shot.c, que chamam
// ajustes_iniciar() no setup. O Modern NAO grava o layout do usuario:
// aplica so o override de runtime em ajustes (ajustes.c), e voltar ao
// Classic (arquivo "classico" ou ausente apos ter sido moderno numa
// sessao anterior nao gravada) restaura a preferencia guardada.
#include "theme2.h"
#include "ajustes.h"
#include "dados.h"
#include <stdio.h>
#include <stdlib.h>

static int modoTema = TEMA2_CLASSICO;
static int iniciadoTema;

int tema2_modo(void) { return modoTema; }

void tema2_iniciar(void) {
  char *txt;
  int m;
  if (iniciadoTema) return;
  iniciadoTema = 1;
  txt = dados_ler("fork-tema.txt");
  m = tema2_ler_arquivo(txt);
  free(txt);
  if (m < 0) return; // sem escolha: preferencia do usuario manda
  modoTema = m;
  if (modoTema == TEMA2_MODERNO) {
    ajustes_definir_home_layout_tema(HOME_LAYOUT_DINAMICA);
    printf("[fork] tema Modern ativo (fork-tema.txt): layout Dinamica em runtime, fundo do tema\n");
  } else {
    ajustes_definir_home_layout_tema(-1); // solta o override: volta o guardado
    printf("[fork] tema Classic (fork-tema.txt)\n");
  }
  fflush(stdout);
}

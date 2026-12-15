// Estado do tema do fork (V2.1/V2.2): caminho unico de inicializacao.
// ajustes_dir()/ajustes_iniciar() chamam tema2_iniciar(); daqui valem o app
// real (main.c), o preview desktop e os harnesses *_shot.c.
//
// Precedencia (documentada, sem fontes concorrentes silenciosas):
//   1. fork-tema.txt valido na pasta de dados -> manda (recuperacao manual,
//      o caminho da V2.0/V2.1; apagar o arquivo volta a valer o Ajustes);
//   2. Ajustes > Aparencia > Tema da interface (AJ_FORK_TEMA, gravado em
//      forkTemaLocal, so deste aparelho);
//   3. padrao Classic.
//
// tema2_modo() le o valor do Ajustes a cada chamada: trocar o tema na tela
// aplica na hora (o fundo interpola no alvo em corviva.c e o layout
// Dinamica e consultado por quadro em ajustes_home_layout()).
#include "theme2.h"
#include "ajustes.h"
#include "dados.h"
#include <stdio.h>
#include <stdlib.h>

static int arquivoModo = -1; // -1 = sem arquivo valido; senao TEMA2_*
static int iniciadoTema;

int tema2_modo(void) {
  if (arquivoModo >= 0) return arquivoModo;
  return ajustes_fork_tema() == TEMA2_MODERNO ? TEMA2_MODERNO : TEMA2_CLASSICO;
}

void tema2_iniciar(void) {
  char *txt;
  int m;
  if (iniciadoTema) return;
  iniciadoTema = 1;
  txt = dados_ler("fork-tema.txt");
  m = tema2_ler_arquivo(txt);
  free(txt);
  if (m >= 0) {
    arquivoModo = m;
    printf("[fork] tema %s pelo fork-tema.txt (recuperacao; apague o arquivo para voltar ao Ajustes)\n",
           m == TEMA2_MODERNO ? "Modern" : "Classic");
    fflush(stdout);
  }
}

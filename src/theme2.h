// DESIGN TOKENS DO FORK (V2): dois temas nomeados sobre o renderer que ja
// existe. Classic = os valores de sempre do upstream (0,051 de fundo,
// esqueleto #2C2C2C, acento branco); Modern = fundo carvao-azulado mais
// profundo, superficie um degrau acima, acento azul comedido e raio de
// foco maior. Nenhum blur novo, nenhum custo por quadro: quem consome le
// os floats (hoje: o fundo vivo em main.c; amanha: telas do redesign).
//
// A leitura do arquivo e pura (tests/theme2.c): "moderno" escolhe o tema
// novo, "classico" volta ao de sempre, qualquer outra coisa e "sem
// escolha" (-1) e o chamador nao toca em nada. Persistencia fica no
// arquivo fork-tema.txt da pasta de dados (padrao fps-cena/sem-idlecap do
// upstream), nao num setting novo ate haver UI para ele.
#ifndef NV_TEMA2_H
#define NV_TEMA2_H
#include <string.h>

enum { TEMA2_CLASSICO = 0, TEMA2_MODERNO = 1, TEMA2_N = 2 };

typedef struct {
  float fundo[3];       // base do glClear / rampas (NV_COR_FUNDO)
  float superficie[3];  // cartao sem arte (NV_COR_ESQUELETO)
  float acento[3];      // foco/selecao e texto de acento sobre o escuro
  float texto[3];       // titulo
  float texto2[3];      // secundario (sinopse, metadados)
  float focoRaio;       // raio do anel de foco, px de layout
} Tema2;

static inline void tema2_obter(int modo, Tema2 *t) {
  if (!t) return;
  if (modo == TEMA2_MODERNO) {
    t->fundo[0] = 0.031f; t->fundo[1] = 0.039f; t->fundo[2] = 0.055f;
    t->superficie[0] = 0.086f; t->superficie[1] = 0.098f; t->superficie[2] = 0.122f;
    t->acento[0] = 0.350f; t->acento[1] = 0.650f; t->acento[2] = 1.000f;
    t->texto[0] = 0.950f; t->texto[1] = 0.960f; t->texto[2] = 0.980f;
    t->texto2[0] = 0.620f; t->texto2[1] = 0.650f; t->texto2[2] = 0.700f;
    t->focoRaio = 24.0f;
  } else {
    t->fundo[0] = 0.051f; t->fundo[1] = 0.051f; t->fundo[2] = 0.051f;
    t->superficie[0] = 0.173f; t->superficie[1] = 0.173f; t->superficie[2] = 0.173f;
    t->acento[0] = 1.000f; t->acento[1] = 1.000f; t->acento[2] = 1.000f;
    t->texto[0] = 1.000f; t->texto[1] = 1.000f; t->texto[2] = 1.000f;
    t->texto2[0] = 0.750f; t->texto2[1] = 0.750f; t->texto2[2] = 0.750f;
    t->focoRaio = 16.0f;
  }
}

// Conteudo do fork-tema.txt -> TEMA2_* ou -1 (sem escolha valida).
// V2.1: casamento EXATO (caixa sensivel) com espacos nas bordas; prefixo
// sem a palabra inteira ("modern") ou sufixo inesperado ("modernoX",
// "moderno extra") e invalido.
static inline int tema2_ler_arquivo(const char *txt) {
  const char *alvo;
  int modo;
  if (!txt) return -1;
  while (*txt == ' ' || *txt == '\t' || *txt == '\r' || *txt == '\n') txt++;
  if (!strncmp(txt, "moderno", 7)) { alvo = txt + 7; modo = TEMA2_MODERNO; }
  else if (!strncmp(txt, "classico", 8)) { alvo = txt + 8; modo = TEMA2_CLASSICO; }
  else return -1;
  while (*alvo == ' ' || *alvo == '\t' || *alvo == '\r' || *alvo == '\n') alvo++;
  return *alvo == 0 ? modo : -1;
}

// FORK V2.4: fator de tamanho de poster (0 Pequeno, 1 Padrao, 2 Grande)
// aplicado sobre o gfx_poster_k() padrao somente na home. Fora da faixa
// cai no Padrao (1.0) — nunca inventa uma escala nova.
static inline float tema2_poster_fator(int modo) {
  static const float f[3] = { 0.85f, 1.0f, 1.18f };
  return (modo >= 0 && modo < 3) ? f[modo] : 1.0f;
}

// Estado do tema (theme2.c): lido UMA vez na inicializacao compartilhada
// (ajustes_iniciar, usado pelo app real, pelo preview desktop e pelos
// harnesses de screenshot). Antes de iniciar: TEMA2_CLASSICO.
int tema2_modo(void);
void tema2_iniciar(void);

#endif

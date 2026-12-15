// TETO DE QUADROS EM OCIOSO (fork Brabal01, feature/v1-1-deep-performance).
//
// O laco principal redesenha a tela a cada vsync mesmo com tudo parado: na
// Samsung 2019 o quadro e fill-bound (clr=62ms no registro D1 8825), entao
// 60 redesenhos/s de uma tela estatica queimam exatamente o recurso escasso.
//
// Regra: depois de NV_IDLECAP_QUIETO_MS sem evento nem upload de textura, e
// sem nada ocupado (player/trailer/video/fpscena/pedidos pendentes), o laco
// espera ate NV_IDLECAP_QUADRO_MS por quadro com SDL_WaitEventTimeout. A
// espera ACORDA na hora em que qualquer evento entra (PushEvent do host ou
// do sistema): latencia de tecla nao muda. Animacoes disparadas por tecla
// comecam com um evento, entao o cap so entra 3 s depois da ultima entrada.
//
// So o chamador decide a classe (main.c: NV_TPK + GPU fraca); este modulo e
// so a aritmetica, testavel sem SDL nem GL (tests/idlecap.c), no mesmo
// estilo de player_pacing.h. Semoconfig: quem nao chama, nao tem o custo.
#ifndef NV_IDLECAP_H
#define NV_IDLECAP_H

#define NV_IDLECAP_QUIETO_MS 3000u // quieto ha pelo menos isto...
#define NV_IDLECAP_QUADRO_MS 50u   // ...para redesenhar no maximo a cada 20 fps

typedef struct {
  unsigned ultimoEvento; // SDL_GetTicks da ultima entrada drenada
  unsigned ultimoUpload; // SDL_GetTicks do ultimo upload de textura
} IdleCapEstado;

static inline void idlecap_evento(IdleCapEstado *s, unsigned agora) {
  s->ultimoEvento = agora;
}
static inline void idlecap_upload(IdleCapEstado *s, unsigned agora) {
  s->ultimoUpload = agora;
}

// 1 = pode esperar em ocioso agora. `ocupado` = player/trailer/video/fpscena
// aberto ou textura pendente. Diferenca em unsigned: virada de relogio de
// 32 bits se resolve sozinha (o problema seria >49 dias quieto).
static inline int idlecap_pode(const IdleCapEstado *s, unsigned agora, int ocupado) {
  if (ocupado) return 0;
  if (agora - s->ultimoEvento < NV_IDLECAP_QUIETO_MS) return 0;
  if (agora - s->ultimoUpload < NV_IDLECAP_QUIETO_MS) return 0;
  return 1;
}

// Quanto falta esperar para fechar o orcamento do quadro (0 = nao esperar).
static inline unsigned idlecap_espera(unsigned decorrido) {
  return decorrido < NV_IDLECAP_QUADRO_MS ? NV_IDLECAP_QUADRO_MS - decorrido : 0u;
}

// V1.2: o prazo e medido do inicio do quadro ATE AGORA, renderizacao ja
// incluida (o lugar certo e depois do swap): um quadro de 40 ms espera
// 10 ms, um de 5 ms espera 45 ms, um de 62 ms nao espera nada. Esperar
// 50 ms fixos antes de desenhar somava o render ao teto (11 fps, nao 20).
// Diferenca em unsigned: a virada do relogio se resolve sozinha.
static inline unsigned idlecap_restante(unsigned inicio, unsigned agora) {
  return idlecap_espera(agora - inicio);
}

#endif

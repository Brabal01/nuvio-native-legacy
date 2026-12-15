// TETO DE QUADROS EM OCIOSO (fork): a regra pura de idlecap.h, sem SDL.
// Cobre: quieto libera, evento/upload recentes seguram, ocupado sempre
// segura, virada do relogio de 32 bits e o orcamento de espera.
#include "idlecap.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  IdleCapEstado s = { 10000u, 10000u };

  // Recem-ativo: nunca libera (nem no instante do evento).
  assert(!idlecap_pode(&s, 10000u, 0));
  assert(!idlecap_pode(&s, 12999u, 0));
  // Quieto ha 3 s exatos e sem upload desde o arranque: libera.
  assert(idlecap_pode(&s, 13000u, 0));
  assert(idlecap_pode(&s, 60000u, 0));

  // Ocupado nunca libera, mesmo quieto ha minutos.
  assert(!idlecap_pode(&s, 60000u, 1));

  // Evento novo zera a contagem de quietude (o upload segue antigo).
  idlecap_evento(&s, 60000u);
  assert(!idlecap_pode(&s, 62999u, 0));
  assert(idlecap_pode(&s, 70000u, 0));

  // Upload recente tambem segura, mesmo sem evento ha muito tempo.
  idlecap_upload(&s, 60000u);
  assert(!idlecap_pode(&s, 62999u, 0));
  assert(idlecap_pode(&s, 63000u, 0));

  // Virada de 32 bits: ultimo evento perto do fim, agora apos a virada.
  s.ultimoEvento = 0xFFFFFFF0u;
  s.ultimoUpload = 0xFFFFFFF0u;
  assert(!idlecap_pode(&s, 100u, 0));       // ~116 ms depois da virada
  assert(idlecap_pode(&s, 0xFFFFFFF0u + 3000u, 0)); // 3 s depois (apos virada)

  // Orcamento de espera do quadro.
  assert(idlecap_espera(0) == 50u);
  assert(idlecap_espera(20) == 30u);
  assert(idlecap_espera(49) == 1u);
  assert(idlecap_espera(50) == 0u);
  assert(idlecap_espera(500) == 0u);

  // V1.2 (deadline pos-render): o restante desconta o tempo JA gasto.
  // Duracoes exigidas: 5, 16, 25, 40, 50, 62 e 100 ms (inicio em 1000).
  assert(idlecap_restante(1000u, 1005u) == 45u); // quadro de 5 ms
  assert(idlecap_restante(1000u, 1016u) == 34u); // 16 ms (1 quadro a 60)
  assert(idlecap_restante(1000u, 1025u) == 25u); // 25 ms
  assert(idlecap_restante(1000u, 1040u) == 10u); // 40 ms: NAO soma 50 cheios
  assert(idlecap_restante(1000u, 1050u) == 0u);  // 50 ms: no teto
  assert(idlecap_restante(1000u, 1062u) == 0u);  // 62 ms: nunca espera
  assert(idlecap_restante(1000u, 1100u) == 0u);  // 100 ms: nunca espera
  // Virada de relogio no meio do quadro.
  assert(idlecap_restante(0xFFFFFFF0u, 0xFFFFFFF0u + 10u) == 40u);
  assert(idlecap_restante(0xFFFFFFF0u, 20u) == 14u); // 36 ms decorridos

  printf("idlecap: OK\n");
  return 0;
}

// MEDIDOR DE LATENCIA DE TECLA->SWAP (fork V1.1/V1.2): anel limitado de
// amostras (ms inteiros) com percentis. Puro e testavel sem SDL (tests/
// latmed.c), no estilo dos outros modulos *_h do upstream.
//
// O anel guarda as ULTIMAS NV_LATMED_MAX amostras: o relatorio de 3 s le o
// anel inteiro, ordena uma copia (256 insercoes sao nada perto de um
// quadro) e zera. Indices: percentil p usa a amostra de ordem
// ceil(p/100 * n) - 1, com n>=1; p=100 e o maximo.
#ifndef NV_LATMED_H
#define NV_LATMED_H

#define NV_LATMED_MAX 256

typedef struct {
  unsigned v[NV_LATMED_MAX];
  int n;   // amostras validas (<= NV_LATMED_MAX)
  int pos; // proxima casa quando o anel enche (sobrescreve a mais antiga)
} LatMed;

static inline void latmed_add(LatMed *m, unsigned ms) {
  if (m->n < NV_LATMED_MAX) m->v[m->n++] = ms;
  else { m->v[m->pos] = ms; m->pos = (m->pos + 1) % NV_LATMED_MAX; }
}

static inline void latmed_zerar(LatMed *m) { m->n = 0; m->pos = 0; }

// Indice (0-based) da amostra do percentil `pct` (1..100) num vetor ORDENADO
// de `n` (>0): ((pct * n) + 99) / 100 - 1, limitado a n-1.
static inline int latmed_indice(int n, int pct) {
  int i;
  if (n <= 0) return -1;
  if (pct < 1) pct = 1;
  if (pct > 100) pct = 100;
  i = (int)(((unsigned)pct * (unsigned)n + 99u) / 100u) - 1;
  return i > n - 1 ? n - 1 : i;
}

// Percentil sobre o anel (ordena uma copia; o anel fica intacto).
static inline unsigned latmed_percentil(const LatMed *m, int pct) {
  unsigned copia[NV_LATMED_MAX];
  int i, j, idx;
  if (!m || m->n <= 0) return 0;
  for (i = 0; i < m->n; i++) copia[i] = m->v[i];
  for (i = 1; i < m->n; i++) {           // insercao: 256 e curto e estavel
    unsigned x = copia[i];
    for (j = i - 1; j >= 0 && copia[j] > x; j--) copia[j + 1] = copia[j];
    copia[j + 1] = x;
  }
  idx = latmed_indice(m->n, pct);
  return idx >= 0 ? copia[idx] : 0;
}

static inline unsigned latmed_maximo(const LatMed *m) {
  return latmed_percentil(m, 100);
}

#endif

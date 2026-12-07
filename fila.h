#ifndef FILA_H
#define FILA_H

/*
 * ===========================================================================
 * fila.h - Fila de inteiros (indices de vertices) usada pela BFS
 * ===========================================================================
 *
 * Fila = estrutura FIFO ("first in, first out"): o primeiro que entra e o
 * primeiro que sai, como uma fila de banco. A BFS precisa disso para
 * visitar as cidades "por camadas" (primeiro as vizinhas, depois as
 * vizinhas das vizinhas, e assim por diante).
 *
 * Implementacao: vetor circular de tamanho fixo.
 *   - "inicio" aponta para quem vai sair;
 *   - "fim" aponta para onde o proximo vai entrar;
 *   - quando um indice chega ao final do vetor, ele volta para 0.
 *
 *   itens: [ 3 | 5 | 8 |   |   | ... ]
 *            ^           ^
 *          inicio       fim        (quantidade = 3)
 *
 * Como o grafo tem no maximo 50 cidades e, na BFS, cada cidade entra na
 * fila no maximo uma vez, 50 posicoes sao suficientes.
 * ===========================================================================
 */

#define TAM_FILA 50

typedef struct {
    int itens[TAM_FILA];
    int inicio;      /* posicao do proximo a sair     */
    int fim;         /* posicao onde entra o proximo  */
    int quantidade;  /* quantos elementos ha na fila  */
} Fila;

void fila_inicializar(Fila *f);
int  fila_vazia(const Fila *f);
int  fila_inserir(Fila *f, int valor); /* 1 = ok, 0 = fila cheia */
int  fila_remover(Fila *f);            /* chamar so se nao estiver vazia */

#endif
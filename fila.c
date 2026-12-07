/*
 * ===========================================================================
 * fila.c - Implementacao da fila circular (usada pela BFS do ALCANCE)
 * ===========================================================================
 * Todas as operacoes sao O(1): nenhuma delas percorre o vetor.
 */

#include "fila.h"

/* Fila vazia: nada dentro, inicio e fim no comeco do vetor. */
void fila_inicializar(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

/* Retorna 1 (verdadeiro) se nao houver nenhum elemento. */
int fila_vazia(const Fila *f) {
    return f->quantidade == 0;
}

/*
 * ENFILEIRAR: coloca o valor no final da fila.
 * O "% TAM_FILA" faz o indice "dar a volta": depois da posicao 49 vem a 0.
 */
int fila_inserir(Fila *f, int valor) {
    if (f->quantidade == TAM_FILA)
        return 0;                          /* fila cheia, nao cabe mais */
    f->itens[f->fim] = valor;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->quantidade++;
    return 1;
}

/*
 * DESENFILEIRAR: tira e devolve o elemento do inicio da fila
 * (o mais antigo sai primeiro: FIFO).
 */
int fila_remover(Fila *f) {
    int valor = f->itens[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->quantidade--;
    return valor;
}
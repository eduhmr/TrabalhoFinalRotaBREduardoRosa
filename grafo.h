#ifndef GRAFO_H
#define GRAFO_H

#include "hash.h" /* para usar TAM_NOME */

/*
 * ===========================================================================
 * grafo.h - Grafo nao direcionado e ponderado com MATRIZ DE ADJACENCIA
 * ===========================================================================
 *
 * Modelagem:
 *   - cada CIDADE e um vertice, identificado por um indice 0..n-1
 *     (a ordem em que foi cadastrada);
 *   - cada ESTRADA e uma aresta com peso = distancia em km.
 *
 * adj[i][j] = distancia em km da estrada entre as cidades i e j,
 *             ou 0 se nao existe estrada (distancias validas sao sempre > 0).
 *
 * Como a estrada e de mao dupla (grafo NAO direcionado),
 * adj[i][j] == adj[j][i], ou seja, a matriz e simetrica.
 *
 * Exemplo com Campinas(0), Jundiai(1), Sao_Paulo(2):
 *
 *                Campinas  Jundiai  Sao_Paulo
 *   Campinas         0        40       105
 *   Jundiai         40         0        60
 *   Sao_Paulo      105        60         0
 *
 * Por que matriz e nao lista de adjacencia?
 *   - no maximo 50 cidades -> 50x50 inteiros = ~10 KB, espaco irrelevante;
 *   - saber se existe estrada entre i e j e O(1): basta olhar adj[i][j];
 *   - codigo mais simples (sem ponteiros nem malloc no grafo);
 *   - o Dijkstra simples ja e O(V^2), entao a lista nao o deixaria mais rapido.
 *
 * O grafo so trabalha com INDICES. Quem traduz nome -> indice e a tabela
 * hash, no main.c. O grafo guarda os nomes apenas para IMPRIMIR a saida.
 * ===========================================================================
 */

#define MAX_CIDADES 50

typedef struct {
    int n;                                 /* quantas cidades ja foram cadastradas */
    char nomes[MAX_CIDADES][TAM_NOME];     /* nomes[i] = nome do vertice i          */
    int adj[MAX_CIDADES][MAX_CIDADES];     /* matriz de adjacencia (km)             */
} Grafo;

/* Construcao do mapa */
void grafo_inicializar(Grafo *g);
int  grafo_adicionar_cidade(Grafo *g, const char *nome); /* novo indice, ou -1 se cheio */
void grafo_adicionar_estrada(Grafo *g, int a, int b, int km);

/* Consultas (cada uma imprime o resultado do comando correspondente) */
void grafo_vizinhos(const Grafo *g, int a);                  /* VIZINHOS           */
void grafo_rota(const Grafo *g, int origem, int destino);    /* ROTA    (Dijkstra) */
void grafo_alcance(const Grafo *g, int origem);              /* ALCANCE (BFS)      */
void grafo_regioes(const Grafo *g);                          /* REGIOES (DFS)      */

#endif
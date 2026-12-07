#ifndef HASH_H
#define HASH_H

/*
 * ===========================================================================
 * hash.h - Tabela hash que traduz NOME DA CIDADE -> INDICE DO VERTICE
 * ===========================================================================
 *
 * Por que existe?
 *   O grafo guarda as cidades em um vetor e se refere a elas por numero
 *   (indice 0, 1, 2, ...). Mas o usuario digita NOMES ("Campinas").
 *   A tabela hash faz essa traducao rapidamente, sem percorrer o vetor de
 *   cidades procurando o nome (o que o enunciado proibe).
 *
 * Regras fixas do enunciado:
 *   - 53 posicoes, sem rehash (a tabela nunca cresce);
 *   - colisoes tratadas por encadeamento separado: cada posicao guarda uma
 *     lista encadeada com todos os nomes que caem ali;
 *   - funcao djb2, posicao = djb2(nome) % 53.
 *
 * Desenho da estrutura (exemplo):
 *
 *   posicoes[0]  -> NULL
 *   ...
 *   posicoes[14] -> [Campinas | 0 | prox] -> NULL
 *   ...
 *   posicoes[52] -> [Santos | 3 | prox] -> NULL
 *
 *   Se duas cidades tiverem a mesma posicao (colisao), a lista fica:
 *   posicoes[k]  -> [CidadeB | 7 | prox] -> [CidadeA | 2 | prox] -> NULL
 * ===========================================================================
 */

#define TAM_HASH 53 /* numero de posicoes da tabela (numero primo)  */
#define TAM_NOME 51 /* nome tem ate 50 caracteres + '\0' no final    */

/* Um no da lista encadeada de uma posicao da tabela. */
typedef struct NoHash {
    char nome[TAM_NOME];   /* chave: nome da cidade             */
    int indice;            /* valor: indice do vertice no grafo */
    struct NoHash *prox;   /* proximo no na mesma posicao       */
} NoHash;

/* A tabela e um vetor de 53 ponteiros; cada um e o inicio de uma lista.
 * Ponteiro NULL = lista vazia (nenhuma cidade naquela posicao). */
typedef struct {
    NoHash *posicoes[TAM_HASH];
} TabelaHash;

/* Calcula o valor de hash bruto (numero grande) de um texto. */
unsigned int djb2(const char *s);

/* Converte o hash bruto em uma posicao valida da tabela (0 a 52). */
int  hash_posicao(const char *nome);

void hash_inicializar(TabelaHash *t);
int  hash_inserir(TabelaHash *t, const char *nome, int indice); /* 1 = inseriu, 0 = ja existia */
int  hash_buscar(const TabelaHash *t, const char *nome);        /* indice, ou -1 se nao existe */
void hash_liberar(TabelaHash *t);

#endif

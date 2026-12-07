/*
 * ===========================================================================
 * hash.c - Implementacao da tabela hash (nome -> indice do vertice)
 * ===========================================================================
 */

#include <stdlib.h> /* malloc, free     */
#include <string.h> /* strcmp, strncpy  */
#include "hash.h"

/*
 * Funcao djb2.
 *
 * Comeca com h = 5381 e, para cada caractere do nome, faz
 *     h = h * 33 + codigo_do_caractere
 * O resultado e um numero "embaralhado": nomes diferentes tendem a dar
 * numeros bem diferentes, o que espalha as cidades pela tabela.
 *
 * Como h e unsigned int, quando o numero passa do limite ele simplesmente
 * "da a volta" (overflow sem sinal e bem definido em C). Por isso todos os
 * grupos obtem o mesmo resultado.
 *
 * O cast (unsigned char) evita valores negativos para caracteres especiais.
 */
unsigned int djb2(const char *s) {
    unsigned int h = 5381;
    while (*s)                              /* ate chegar no '\0' do nome */
        h = h * 33 + (unsigned char)*s++;   /* usa o caractere e avanca   */
    return h;
}

/*
 * Posicao da tabela onde o nome deve ficar: resto da divisao por 53,
 * portanto sempre um valor entre 0 e 52.
 * Exemplo do enunciado: Campinas -> 14, Santos -> 52.
 */
int hash_posicao(const char *nome) {
    return (int)(djb2(nome) % TAM_HASH);
}

/* Deixa todas as 53 listas vazias (todas as posicoes apontam para NULL). */
void hash_inicializar(TabelaHash *t) {
    int i;
    for (i = 0; i < TAM_HASH; i++)
        t->posicoes[i] = NULL;
}

/*
 * BUSCA: devolve o indice do vertice da cidade, ou -1 se ela nao existe.
 *
 * 1) Calcula a posicao do nome com a funcao hash;
 * 2) Percorre SOMENTE a lista daquela posicao comparando os nomes.
 *
 * Nunca olhamos as outras 52 posicoes nem o vetor de cidades do grafo.
 * Como as cidades se espalham pela tabela, cada lista costuma ter 0 ou 1
 * no, entao a busca e O(1) em media.
 */
int hash_buscar(const TabelaHash *t, const char *nome) {
    NoHash *atual = t->posicoes[hash_posicao(nome)]; /* inicio da lista certa */
    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0)  /* strcmp == 0: nomes iguais */
            return atual->indice;
        atual = atual->prox;                 /* vai para o proximo no     */
    }
    return -1; /* chegou ao fim da lista sem achar: cidade nao cadastrada */
}

/*
 * INSERCAO: guarda o par (nome, indice) na tabela.
 *
 * Se o nome ja estiver na tabela, nao insere e retorna 0 (isso nunca deve
 * acontecer, pois o main.c ja verifica cidade repetida antes de chamar).
 *
 * O novo no entra no INICIO da lista da sua posicao. Assim nao e preciso
 * andar ate o fim da lista: a insercao em si e O(1).
 *
 *   Antes:  posicoes[pos] -> [A] -> NULL
 *   Depois: posicoes[pos] -> [novo] -> [A] -> NULL
 */
int hash_inserir(TabelaHash *t, const char *nome, int indice) {
    int pos;
    NoHash *novo;

    if (hash_buscar(t, nome) != -1)
        return 0;

    /* Cada no e alocado dinamicamente (por isso o FIM precisa liberar). */
    novo = (NoHash *)malloc(sizeof(NoHash));
    if (novo == NULL)
        return 0; /* sem memoria */

    /* Copia o nome com seguranca (no maximo 50 caracteres + '\0'). */
    strncpy(novo->nome, nome, TAM_NOME - 1);
    novo->nome[TAM_NOME - 1] = '\0';
    novo->indice = indice;

    /* Encadeia o novo no na frente da lista. */
    pos = hash_posicao(nome);
    novo->prox = t->posicoes[pos]; /* novo aponta para o antigo primeiro */
    t->posicoes[pos] = novo;       /* a posicao passa a apontar para o novo */
    return 1;
}

/*
 * Libera todos os nos de todas as listas (chamado no comando FIM).
 * Guardamos o "prox" ANTES do free, porque depois do free o no nao pode
 * mais ser acessado.
 */
void hash_liberar(TabelaHash *t) {
    int i;
    for (i = 0; i < TAM_HASH; i++) {
        NoHash *atual = t->posicoes[i];
        while (atual != NULL) {
            NoHash *prox = atual->prox;
            free(atual);
            atual = prox;
        }
        t->posicoes[i] = NULL;
    }
}

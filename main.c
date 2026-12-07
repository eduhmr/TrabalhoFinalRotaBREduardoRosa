/*
 * ===========================================================================
 * main.c - RotaBR: le os comandos da entrada padrao, um por linha, ate FIM
 * ===========================================================================
 *
 * Divisao de responsabilidades:
 *   - main.c  : le e interpreta cada comando, traduz NOMES em INDICES pela
 *               hash e chama a funcao certa do grafo;
 *   - hash.c  : nome -> indice (nunca ha busca linear pelo nome);
 *   - grafo.c : algoritmos, trabalhando so com indices;
 *   - fila.c  : fila usada pela BFS.
 *
 * Fluxo de um comando, ex.: "VIZINHOS Campinas"
 *   1) fgets le a linha inteira;
 *   2) sscanf separa: cmd = "VIZINHOS", a = "Campinas";
 *   3) imprime o cabecalho "> VIZINHOS Campinas";
 *   4) hash_buscar("Campinas") devolve o indice (ex.: 0) ou -1;
 *   5) se existe, chama grafo_vizinhos(&g, 0); senao imprime o ERRO.
 * ===========================================================================
 */

#include <stdio.h>
#include <string.h>
#include "hash.h"
#include "grafo.h"

/* Mensagem padrao do enunciado para cidade inexistente. */
static void erro_nao_encontrada(const char *nome) {
    printf("ERRO: cidade %s nao encontrada\n", nome);
}

/*
 * CIDADE <nome>: nao imprime nada quando da certo.
 * A cidade precisa ser registrada nas DUAS estruturas:
 *   - no grafo, que lhe da um indice (vertice);
 *   - na hash, que guarda nome -> esse indice.
 */
static void cmd_cidade(Grafo *g, TabelaHash *t, const char *nome) {
    int indice;
    if (hash_buscar(t, nome) != -1) {        /* cadastrar duas vezes e erro */
        printf("ERRO: cidade %s ja cadastrada\n", nome);
        return;
    }
    indice = grafo_adicionar_cidade(g, nome);
    if (indice == -1) {                      /* ja ha 50 cidades */
        printf("ERRO: limite de %d cidades atingido\n", MAX_CIDADES);
        return;
    }
    hash_inserir(t, nome, indice);
}

/*
 * ESTRADA <a> <b> <km>: nao imprime nada quando da certo.
 * As duas cidades precisam existir (encontradas pela hash) e a distancia
 * precisa ser positiva.
 */
static void cmd_estrada(Grafo *g, const TabelaHash *t, const char *a, const char *b, int km) {
    int ia = hash_buscar(t, a);
    int ib = hash_buscar(t, b);
    if (ia == -1) { erro_nao_encontrada(a); return; }
    if (ib == -1) { erro_nao_encontrada(b); return; }
    if (km <= 0) {
        printf("ERRO: distancia invalida\n");
        return;
    }
    if (ia == ib) {
        printf("ERRO: estrada de %s para ela mesma\n", a);
        return;
    }
    grafo_adicionar_estrada(g, ia, ib, km);
}

int main(void) {
    static Grafo g; /* static: a matriz 50x50 fica fora da pilha */
    TabelaHash t;
    char linha[256];                           /* linha inteira lida       */
    char cmd[32], a[TAM_NOME], b[TAM_NOME];    /* pedacos da linha         */
    int km, lidos, ia, ib;

    grafo_inicializar(&g);
    hash_inicializar(&t);

    /* Laco principal: uma iteracao por linha da entrada.
     * fgets devolve NULL quando a entrada acaba (fim do arquivo). */
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        /*
         * Alguns editores (Bloco de Notas) e o pipe do PowerShell colocam 3
         * bytes invisiveis no inicio do texto: o "BOM" do UTF-8 (EF BB BF).
         * Se eles aparecerem, sao removidos para o 1o comando ser reconhecido.
         */
        if ((unsigned char)linha[0] == 0xEF && (unsigned char)linha[1] == 0xBB &&
            (unsigned char)linha[2] == 0xBF)
            memmove(linha, linha + 3, strlen(linha + 3) + 1);

        /*
         * sscanf separa a linha por espacos em ate 4 pedacos:
         *   cmd (comando), a (1a cidade), b (2a cidade), km (numero).
         * "lidos" diz quantos pedacos foram encontrados. Ex.:
         *   "REGIOES"                       -> lidos = 1
         *   "VIZINHOS Campinas"             -> lidos = 2
         *   "ROTA Limeira Santos"           -> lidos = 3
         *   "ESTRADA Campinas Jundiai 40"   -> lidos = 4
         * Os limites %31s e %50s impedem estourar os vetores.
         */
        lidos = sscanf(linha, "%31s %50s %50s %d", cmd, a, b, &km);
        if (lidos < 1)
            continue; /* linha em branco: ignora */

        /* Cada comando confere se recebeu os argumentos de que precisa
         * (lidos >= ...). Se faltar algo, cai no "comando invalido". */
        if (strcmp(cmd, "FIM") == 0) {
            break;
        } else if (strcmp(cmd, "CIDADE") == 0 && lidos >= 2) {
            cmd_cidade(&g, &t, a);
        } else if (strcmp(cmd, "ESTRADA") == 0 && lidos == 4) {
            cmd_estrada(&g, &t, a, b, km);
        } else if (strcmp(cmd, "HASH") == 0 && lidos >= 2) {
            /* Mostra em que posicao (0..52) da tabela a cidade esta. */
            printf("> HASH %s\n", a);
            if (hash_buscar(&t, a) == -1)
                erro_nao_encontrada(a);
            else
                printf("%s -> posicao %d\n", a, hash_posicao(a));
        } else if (strcmp(cmd, "VIZINHOS") == 0 && lidos >= 2) {
            printf("> VIZINHOS %s\n", a);
            ia = hash_buscar(&t, a);              /* nome -> indice */
            if (ia == -1) erro_nao_encontrada(a);
            else          grafo_vizinhos(&g, ia);
        } else if (strcmp(cmd, "ROTA") == 0 && lidos >= 3) {
            printf("> ROTA %s %s\n", a, b);
            ia = hash_buscar(&t, a);
            ib = hash_buscar(&t, b);
            if (ia == -1)      erro_nao_encontrada(a);
            else if (ib == -1) erro_nao_encontrada(b);
            else               grafo_rota(&g, ia, ib);  /* Dijkstra */
        } else if (strcmp(cmd, "ALCANCE") == 0 && lidos >= 2) {
            printf("> ALCANCE %s\n", a);
            ia = hash_buscar(&t, a);
            if (ia == -1) erro_nao_encontrada(a);
            else          grafo_alcance(&g, ia);        /* BFS */
        } else if (strcmp(cmd, "REGIOES") == 0) {
            printf("> REGIOES\n");
            grafo_regioes(&g);                          /* DFS */
        } else {
            printf("ERRO: comando invalido: %s\n", cmd);
        }
    }

    /* FIM (ou fim do arquivo): libera a memoria alocada pela hash.
     * O grafo usa vetores estaticos, entao nao precisa de free. */
    hash_liberar(&t);
    return 0;
}
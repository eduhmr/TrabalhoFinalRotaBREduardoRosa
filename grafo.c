/*
 * ===========================================================================
 * grafo.c - Construcao do grafo e algoritmos das consultas
 * ===========================================================================
 *   VIZINHOS -> leitura de uma linha da matriz
 *   ROTA     -> Dijkstra O(V^2) (sem heap)
 *   ALCANCE  -> BFS (busca em largura) com fila
 *   REGIOES  -> DFS (busca em profundidade) recursiva
 *
 * Todas as funcoes recebem INDICES de vertices (ja traduzidos pela hash).
 * ===========================================================================
 */

#include <stdio.h>
#include <string.h>
#include "grafo.h"
#include "fila.h"

/* Valor que representa "distancia ainda desconhecida" no Dijkstra.
 * E bem maior que qualquer soma de distancias real do mapa. */
#define INFINITO 1000000000

/* ------------------------------------------------------------------ */
/* Construcao do grafo                                                 */
/* ------------------------------------------------------------------ */

/* Grafo vazio: nenhuma cidade e nenhuma estrada (matriz toda zerada). */
void grafo_inicializar(Grafo *g) {
    int i, j;
    g->n = 0;
    for (i = 0; i < MAX_CIDADES; i++)
        for (j = 0; j < MAX_CIDADES; j++)
            g->adj[i][j] = 0;
}

/*
 * Cadastra uma cidade: ela recebe o proximo indice livre (0, 1, 2, ...).
 * Ex.: a 1a cidade cadastrada e o vertice 0, a 2a e o vertice 1, etc.
 * Retorna o indice dado a cidade, ou -1 se ja ha 50 cidades.
 */
int grafo_adicionar_cidade(Grafo *g, const char *nome) {
    if (g->n == MAX_CIDADES)
        return -1;
    strncpy(g->nomes[g->n], nome, TAM_NOME - 1);
    g->nomes[g->n][TAM_NOME - 1] = '\0';
    g->n++;
    return g->n - 1;
}

/*
 * Cadastra uma estrada de mao dupla: preenche as DUAS posicoes simetricas
 * da matriz (a->b e b->a). Se a estrada ja existia, a distancia antiga e
 * substituida pela nova.
 */
void grafo_adicionar_estrada(Grafo *g, int a, int b, int km) {
    g->adj[a][b] = km;
    g->adj[b][a] = km;
}

/* ------------------------------------------------------------------ */
/* Ordem alfabetica                                                    */
/* ------------------------------------------------------------------ */

/*
 * Preenche ordem[] com os indices 0..n-1 ordenados pelo NOME da cidade.
 * Os nomes em si nao mudam de lugar; so a lista de indices e ordenada.
 *
 * Exemplo: nomes = {Santos, Campinas, Limeira}  (indices 0, 1, 2)
 *          ordem = {1, 2, 0}  ->  Campinas, Limeira, Santos
 *
 * Algoritmo: insertion sort. Cada indice novo e "encaixado" na posicao
 * certa entre os ja ordenados, empurrando os maiores uma casa para a
 * direita. strcmp(x, y) > 0 significa que x vem depois de y no alfabeto.
 *
 * VIZINHOS, ALCANCE e REGIOES percorrem os vertices nessa ordem, por isso
 * a saida ja sai em ordem alfabetica, como o enunciado exige.
 */
static void ordem_alfabetica(const Grafo *g, int ordem[]) {
    int i, j, chave;
    for (i = 0; i < g->n; i++) {
        chave = i;      /* indice que vamos encaixar */
        j = i - 1;
        while (j >= 0 && strcmp(g->nomes[ordem[j]], g->nomes[chave]) > 0) {
            ordem[j + 1] = ordem[j]; /* empurra o maior para a direita */
            j--;
        }
        ordem[j + 1] = chave;        /* encaixa na posicao certa */
    }
}

/* ------------------------------------------------------------------ */
/* VIZINHOS                                                            */
/* ------------------------------------------------------------------ */

/*
 * Na matriz, os vizinhos de a sao as colunas v da linha a com adj[a][v] > 0.
 * Percorremos as colunas em ordem alfabetica e imprimimos "Nome km".
 */
void grafo_vizinhos(const Grafo *g, int a) {
    int ordem[MAX_CIDADES];
    int k, v;
    ordem_alfabetica(g, ordem);
    for (k = 0; k < g->n; k++) {
        v = ordem[k];
        if (g->adj[a][v] > 0)  /* existe estrada entre a e v */
            printf("%s %d\n", g->nomes[v], g->adj[a][v]);
    }
}

/* ------------------------------------------------------------------ */
/* ROTA - Dijkstra, sem heap                                          */
/* ------------------------------------------------------------------ */

/*
 * Encontra o caminho de MENOR SOMA DE KM entre origem e destino.
 *
 * Ideia: comecando pela origem (distancia 0), a cada passo "fechamos" a
 * cidade aberta mais proxima. Quando uma cidade e fechada, sua distancia e
 * definitiva: como todas as distancias sao positivas, nenhum outro caminho
 * pode chegar nela gastando menos. Em seguida, usamos essa cidade para
 * tentar encurtar o caminho ate as vizinhas dela (relaxamento).
 *
 * Por que nao BFS? A BFS acha o caminho com MENOS ESTRADAS, nao com menos km.
 * No exemplo do enunciado:
 *   BFS:      Limeira -> Campinas -> Sao_Paulo -> Santos            = 235 km
 *   Dijkstra: Limeira -> Campinas -> Jundiai -> Sao_Paulo -> Santos = 230 km
 *
 * Complexidade: o laco externo roda ate V vezes; dentro dele, escolher o
 * minimo varre V cidades e o relaxamento varre a linha da matriz (V).
 * Total: O(V^2).
 */
void grafo_rota(const Grafo *g, int origem, int destino) {
    int dist[MAX_CIDADES];      /* menor distancia conhecida ate cada cidade   */
    int anterior[MAX_CIDADES];  /* de onde chegamos nela no melhor caminho     */
    int fechado[MAX_CIDADES];   /* 1 = distancia definitiva, nao muda mais     */
    int caminho[MAX_CIDADES];   /* trajeto final (montado de tras para frente) */
    int i, passo, u, v, tam;

    /* Inicio: nao conhecemos caminho para ninguem, exceto a propria origem. */
    for (i = 0; i < g->n; i++) {
        dist[i] = INFINITO;
        anterior[i] = -1;   /* -1 = ninguem antes (fim da cadeia) */
        fechado[i] = 0;
    }
    dist[origem] = 0;

    for (passo = 0; passo < g->n; passo++) {
        /* 1) ESCOLHA: a cidade ainda aberta com menor dist.
         *    Sem heap, simplesmente varremos o vetor inteiro: O(V). */
        u = -1;
        for (v = 0; v < g->n; v++)
            if (!fechado[v] && dist[v] != INFINITO && (u == -1 || dist[v] < dist[u]))
                u = v;

        if (u == -1)        /* nenhuma aberta alcancavel: as que sobraram */
            break;          /* nao tem caminho a partir da origem          */
        fechado[u] = 1;     /* dist[u] agora e definitiva */
        if (u == destino)   /* destino fechado: ja temos a resposta, */
            break;          /* nao precisa processar o resto          */

        /* 2) RELAXAMENTO: para cada vizinho v de u, se ir "ate u e depois
         *    pegar a estrada u-v" for mais curto do que o melhor caminho
         *    conhecido ate v, atualizamos dist[v] e lembramos que viemos de u. */
        for (v = 0; v < g->n; v++) {
            if (g->adj[u][v] > 0 && !fechado[v] && dist[u] + g->adj[u][v] < dist[v]) {
                dist[v] = dist[u] + g->adj[u][v];
                anterior[v] = u;
            }
        }
    }

    /* Destino nunca foi alcancado: estao em regioes diferentes. */
    if (dist[destino] == INFINITO) {
        printf("SEM ROTA\n");
        return;
    }

    /* Reconstrucao do trajeto: partindo do destino, seguimos anterior[]
     * ate chegar na origem (cujo anterior e -1).
     * Ex.: Santos <- Sao_Paulo <- Jundiai <- Campinas <- Limeira */
    tam = 0;
    for (v = destino; v != -1; v = anterior[v])
        caminho[tam++] = v;

    /* caminho[] ficou invertido (destino ... origem): imprimimos de tras
     * para frente para mostrar origem -> ... -> destino. */
    for (i = tam - 1; i >= 0; i--) {
        printf("%s", g->nomes[caminho[i]]);
        if (i > 0)
            printf(" -> ");
    }
    printf(" (%d km)\n", dist[destino]);
}

/* ------------------------------------------------------------------ */
/* ALCANCE - BFS (busca em largura) com fila                           */
/* ------------------------------------------------------------------ */

/*
 * Descobre todas as cidades que podem ser alcancadas saindo da origem,
 * usando qualquer quantidade de estradas.
 *
 * BFS: a origem entra na fila. Enquanto a fila nao estiver vazia, tiramos
 * uma cidade u e colocamos na fila todos os vizinhos dela que ainda nao
 * foram visitados. A busca se espalha "em ondas" a partir da origem.
 *
 * Marcamos visitado[v] = 1 no momento em que v ENTRA na fila (e nao quando
 * sai). Assim nenhuma cidade entra duas vezes, e a fila de 50 posicoes basta.
 *
 * Complexidade com matriz: cada cidade sai da fila uma vez e, ao sair,
 * percorremos a linha dela inteira (V colunas): O(V^2).
 */
void grafo_alcance(const Grafo *g, int origem) {
    int visitado[MAX_CIDADES];
    int ordem[MAX_CIDADES];
    int i, k, u, v, primeiro;
    Fila f;

    for (i = 0; i < g->n; i++)
        visitado[i] = 0;

    fila_inicializar(&f);
    visitado[origem] = 1;
    fila_inserir(&f, origem);

    while (!fila_vazia(&f)) {
        u = fila_remover(&f);                /* proxima cidade a explorar */
        for (v = 0; v < g->n; v++) {
            if (g->adj[u][v] > 0 && !visitado[v]) {
                visitado[v] = 1;  /* marca ao entrar, para nao entrar duas vezes */
                fila_inserir(&f, v);
            }
        }
    }

    /* Imprime as visitadas (menos a origem) em ordem alfabetica,
     * separadas por um espaco. "primeiro" evita um espaco antes do 1o nome. */
    ordem_alfabetica(g, ordem);
    primeiro = 1;
    for (k = 0; k < g->n; k++) {
        v = ordem[k];
        if (visitado[v] && v != origem) {
            if (!primeiro)
                printf(" ");
            printf("%s", g->nomes[v]);
            primeiro = 0;
        }
    }
    printf("\n");
}

/* ------------------------------------------------------------------ */
/* REGIOES - DFS (busca em profundidade) recursiva                     */
/* ------------------------------------------------------------------ */

/*
 * Marca u e tudo que se alcanca a partir dele com o numero da regiao "id".
 *
 * DFS: ao visitar u, chamamos a funcao de novo para o primeiro vizinho nao
 * marcado, que chama para o vizinho dele, e assim por diante: a busca vai
 * "o mais fundo possivel" antes de voltar. A pilha de chamadas da recursao
 * faz o papel da pilha da DFS. regiao[v] != -1 funciona como "ja visitado".
 */
static void dfs(const Grafo *g, int u, int regiao[], int id) {
    int v;
    regiao[u] = id;
    for (v = 0; v < g->n; v++)
        if (g->adj[u][v] > 0 && regiao[v] == -1)
            dfs(g, v, regiao, id);
}

/*
 * Conta e lista as regioes isoladas (componentes conexas) do mapa.
 *
 * Para cada cidade ainda sem regiao, iniciamos uma DFS nova: tudo o que ela
 * alcanca forma UMA regiao. O numero de DFS iniciadas = numero de regioes.
 *
 * Truque da ordem: os vertices sao percorridos em ORDEM ALFABETICA. Assim,
 * a cidade que inicia cada nova DFS e a primeira (alfabeticamente) da sua
 * regiao, e as regioes ja ficam numeradas na ordem pedida pelo enunciado
 * ("ordenadas pela primeira cidade de cada uma"). Na hora de imprimir,
 * tambem percorremos em ordem alfabetica, entao cada regiao sai ordenada.
 *
 * Complexidade com matriz: cada cidade e visitada uma vez pela DFS e, em
 * cada visita, percorremos sua linha inteira: O(V^2).
 */
void grafo_regioes(const Grafo *g) {
    int regiao[MAX_CIDADES]; /* regiao[v] = numero da regiao de v (-1 = nao visitado) */
    int ordem[MAX_CIDADES];
    int i, k, r, total;

    for (i = 0; i < g->n; i++)
        regiao[i] = -1;
    ordem_alfabetica(g, ordem);

    /* Fase 1: descobrir as regioes. */
    total = 0;
    for (k = 0; k < g->n; k++) {
        if (regiao[ordem[k]] == -1) {         /* cidade de uma regiao nova */
            dfs(g, ordem[k], regiao, total);  /* marca a regiao inteira    */
            total++;
        }
    }

    /* Fase 2: imprimir. Para cada regiao r, listamos (em ordem alfabetica)
     * as cidades marcadas com r. */
    printf("%d regioes\n", total);
    for (r = 0; r < total; r++) {
        printf("Regiao %d:", r + 1);           /* regioes numeradas a partir de 1 */
        for (k = 0; k < g->n; k++)
            if (regiao[ordem[k]] == r)
                printf(" %s", g->nomes[ordem[k]]);
        printf("\n");
    }
}
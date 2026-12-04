#include <stdio.h>
#include <stdlib.h>
#include "algoritmos.h"

static int dfsTopologica(Grafo *g, int v, int estado[], int ordem[], int *pos) {
    estado[v] = 1; //marca o vértice como em processamento
    for (No *p = g->lista[v]; p != NULL; p = p->prox) { //percorre os vértices adjacentes
        int u = p->destino;

        // Um vértice ainda em processamento indica um ciclo.
        if (estado[u] == 1)  //se encontrar um vértice em processamento, existe ciclo
            return 0;
        if (estado[u] == 0) {  //se o vértice ainda não foi visitado
            if (!dfsTopologica(g, u, estado, ordem, pos))
                return 0;
        }
    }
    estado[v] = 2;  //marca o vértice como finalizado

    // Insere o vértice ao final da ordenação, em ordem inversa de conclusão.
    ordem[--(*pos)] = v;  //insere o vértice na ordenação após finalizar seus adjacentes
    return 1;
}

int ordenacaoTopologica(Grafo *g, int *ordem) {
    if (g == NULL || ordem == NULL)
        return 0;
    int *estado = calloc(g->V, sizeof(int));  //inicializa todos os vértices como não visitados
    if (estado == NULL)
        return 0;
    int pos = g->V;
    for (int i = 0; i < g->V; i++) {  //percorre todos os vértices do grafo
        if (estado[i] == 0) {
            if (!dfsTopologica(g, i, estado, ordem, &pos)) {
                free(estado);  //libera a memória antes de retornar
                return 0;
            }
        }
    }

    free(estado);  //libera o vetor de estados
    return 1;
}

static int dfsCicloDirecionado(Grafo *g, int v, int estado[]) {
    estado[v] = 1;  //marca o vértice como em processamento
    for (No *p = g->lista[v]; p != NULL; p = p->prox) {  //percorre os adjacentes
        int u = p->destino;

        // Encontrar um vértice ativo significa que existe um ciclo.
        if (estado[u] == 1)
            return 1;
        if (estado[u] == 0) {   //continua a busca se o vértice ainda não foi visitado
            if (dfsCicloDirecionado(g, u, estado))
                return 1;
        }
    }
    estado[v] = 2; //marca o vértice como finalizado
    return 0;
}

int temCicloDirecionado(Grafo *g) {
    if (g == NULL)
        return 0;
    int *estado = calloc(g->V, sizeof(int)); //inicializa todos os vértices como não visitados
    if (estado == NULL)
        return 0;
    for (int i = 0; i < g->V; i++) {  //verifica todos os vértices do grafo
        if (estado[i] == 0) {
            if (dfsCicloDirecionado(g, i, estado)) {
                free(estado);
                return 1;  //retorna 1 se encontrar um ciclo

            }
        }
    }

    free(estado);
    return 0;  //nenhum ciclo encontrado
}

static int dfsCicloNaoDirecionado(Grafo *g, int v, int pai, int visitado[]) {
    visitado[v] = 1;   //marca o vértice como visitado
    for (No *p = g->lista[v]; p != NULL; p = p->prox) {  //percorre os adjacentes
        int u = p->destino;
        if (!visitado[u]) {   //se ainda não foi visitado, continua a busca
            if (dfsCicloNaoDirecionado(g, u, v, visitado))
                return 1;
        }
        // Ignora a aresta que retorna ao pai; as demais indicam ciclo.
        else if (u != pai) {
            return 1;
        }
    }

    return 0;
}

int temCicloNaoDirecionado(Grafo *g) {
    if (g == NULL)
        return 0;
    int *visitado = calloc(g->V, sizeof(int));  //inicializa todos os vértices como não visitados
    if (visitado == NULL)
        return 0;
    for (int i = 0; i < g->V; i++) {  //percorre todos os vértices do grafo
        if (!visitado[i]) {
            if (dfsCicloNaoDirecionado(g, i, -1, visitado)) {
                free(visitado);
                return 1;  //retorna 1 se encontrar um ciclo
            }
        }
    }

    free(visitado);
    return 0;
}

void testarAlgoritmos(Grafo *g, const char *nome, int direcionado) {
    if (g == NULL)
        return;
    printf("\n%s\n", nome);
    if (direcionado) {
        int *ordem = malloc(g->V * sizeof(int));
        if (ordem == NULL)
            return;
        if (ordenacaoTopologica(g, ordem)) {
            printf("Ordenacao topologica: ");
            
            for (int i = 0; i < g->V; i++)
                printf("%d ", ordem[i]);

            printf("\n");
        } else {
            printf("Nao existe ordenacao topologica.\n");
        }
        printf("Possui ciclo direcionado: %s\n",
               temCicloDirecionado(g) ? "Sim" : "Nao");

        free(ordem);
    } else {
        printf("Possui ciclo nao direcionado: %s\n",
               temCicloNaoDirecionado(g) ? "Sim" : "Nao");
    }
}


// FORTEMENTE CONEXO 

/* DFS usada na primeira etapa do algoritmo de Kosaraju */
static void dfsKosaraju1(Grafo *g, int v, int visitado[], int pilha[], int *topo) {

    // Marca o vértice atual como visitado.
    visitado[v] = 1;

    // Percorre todos os vizinhos do vértice atual.
    for (No *p = g->lista[v]; p != NULL; p = p->prox) {

        // Obtém o destino da aresta atual.
        int u = p->destino;

        // Se o vizinho ainda não foi visitado, realiza uma DFS nele.
        if (!visitado[u]) {
            dfsKosaraju1(g, u, visitado, pilha, topo);
        }
    }

    // Depois de visitar todos os vizinhos, coloca o vértice na pilha.
    // Isso registra a ordem de término das buscas em profundidade.
    pilha[(*topo)++] = v;
}


/* DFS usada na segunda etapa */
static void dfsKosaraju2(Grafo *g, int v, int visitado[]) {

    // Marca o vértice atual como visitado.
    visitado[v] = 1;

    // Exibe o vértice que pertence à componente encontrada.
    printf("%d ", v);

    // Percorre todos os vizinhos do vértice atual.
    for (No *p = g->lista[v]; p != NULL; p = p->prox) {

        // Obtém o destino da aresta atual.
        int u = p->destino;

        // Se o vizinho ainda não foi visitado, continua a DFS.
        if (!visitado[u]) {
            dfsKosaraju2(g, u, visitado);
        }
    }
}


/* Cria o grafo transposto */
static Grafo *transporGrafo(Grafo *g) {

    // Cria um novo grafo com a mesma quantidade de vértices.
    Grafo *transposto = criarGrafo(g->V);

    // Verifica se a criação do grafo foi realizada corretamente.
    if (transposto == NULL)
        return NULL;

    // Percorre todos os vértices do grafo original.
    for (int v = 0; v < g->V; v++) {

        // Percorre todas as arestas que saem do vértice atual.
        for (No *p = g->lista[v]; p != NULL; p = p->prox) {

            // Inverte a direção da aresta:
            // uma aresta de v para destino passa a ser de destino para v.
            adicionarAresta(
                transposto,
                p->destino,
                v,
                p->peso,
                1
            );
        }
    }

    // Retorna o grafo com todas as arestas invertidas.
    return transposto;
}


/* Algoritmo de Kosaraju */
void componentesFortementeConexos(Grafo *g, int direcionado) {

    // Verifica se o grafo recebido existe.
    if (g == NULL)
        return;

    // Verifica se o grafo é direcionado.
    // O algoritmo de Kosaraju é utilizado para grafos direcionados.
    if (!direcionado) {
        printf("\n=== COMPONENTES FORTEMENTE CONEXAS ===\n");
        printf("Nao e possivel aplicar CFC em grafo nao direcionado.\n");
        return;
    }

    // Aloca um vetor para controlar quais vértices já foram visitados.
    // O calloc inicializa todas as posições com zero.
    int *visitado = calloc(g->V, sizeof(int));

    // Aloca um vetor que funcionará como pilha para armazenar
    // os vértices de acordo com a ordem de término da primeira DFS.
    int *pilha = malloc(g->V * sizeof(int));

    // Verifica se as alocações de memória foram realizadas corretamente.
    if (visitado == NULL || pilha == NULL) {
        free(visitado);
        free(pilha);
        return;
    }

    // Controla a posição disponível na pilha.
    int topo = 0;

    /* Primeira DFS */

    // Percorre todos os vértices para garantir que nenhum fique sem visita.
    for (int i = 0; i < g->V; i++) {

        // Se o vértice ainda não foi visitado, inicia uma DFS nele.
        if (!visitado[i]) {
            dfsKosaraju1(g, i, visitado, pilha, &topo);
        }
    }

    // Cria o grafo transposto, invertendo a direção de todas as arestas.
    Grafo *transposto = transporGrafo(g);

    // Verifica se a criação do grafo transposto foi realizada corretamente.
    if (transposto == NULL) {
        free(visitado);
        free(pilha);
        return;
    }

    // Zera o vetor de visitados para permitir uma nova DFS.
    // Assim, os vértices poderão ser visitados novamente na segunda etapa.
    for (int i = 0; i < g->V; i++) {
        visitado[i] = 0;
    }

    // Exibe o título dos resultados.
    printf("\n=== COMPONENTES FORTEMENTE CONEXAS ===\n");

    // Contador para identificar cada componente encontrada.
    int componente = 1;

    /* Segunda DFS, na ordem inversa da primeira */

    // Percorre a pilha do último elemento inserido até o primeiro.
    // Essa ordem é fundamental para o funcionamento de Kosaraju.
    for (int i = topo - 1; i >= 0; i--) {

        // Recupera o vértice armazenado na posição atual da pilha.
        int v = pilha[i];

        // Se o vértice ainda não foi visitado, inicia uma nova componente.
        if (!visitado[v]) {

            // Exibe o número da componente encontrada.
            printf("Componente %d: ", componente);

            // Realiza a DFS no grafo transposto.
            // Todos os vértices alcançados nessa busca pertencem
            // à mesma componente fortemente conexa.
            dfsKosaraju2(transposto, v, visitado);

            // Pula para a próxima linha após exibir a componente.
            printf("\n");

            // Incrementa o número da próxima componente.
            componente++;
        }
    }

    // Libera a memória utilizada pelo vetor de visitados.
    free(visitado);

    // Libera a memória utilizada pela pilha.
    free(pilha);

    // Libera o grafo transposto, que não será mais utilizado.
    liberarGrafo(transposto);
}


void testarGrafoGrande() {

    // Define a quantidade de vértices do grafo grande.
    int V = 5000;

    // Variáveis utilizadas para armazenar o início e o fim da medição.
    clock_t inicio, fim;

    // Registra o instante inicial da medição.
    inicio = clock();

    // Cria o grafo com 5000 vértices.
    Grafo *g = criarGrafo(V);

    // Verifica se a criação do grafo foi realizada corretamente.
    if (g == NULL) {
        printf("Erro ao criar grafo!\n");
        return;
    }

    // Adiciona as arestas ao grafo.
    for (int i = 0; i < V; i++) {

        // Cria uma aresta do vértice atual para o próximo vértice.
        // O operador % garante que, ao chegar ao último vértice,
        // a conexão volte para o vértice zero.
        adicionarAresta(g, i, (i + 1) % V, 1, 1);

        // Cria uma aresta do vértice atual para o vértice dois à frente.
        adicionarAresta(g, i, (i + 2) % V, 1, 1);

        // Cria uma aresta do vértice atual para o vértice três à frente.
        adicionarAresta(g, i, (i + 3) % V, 1, 1);
    }

    // Executa os outros algoritmos de teste no grafo grande.
    // O valor 1 indica que o grafo é direcionado.
    testarAlgoritmos(g, "GRAFO GRANDE", 1);

    // Executa o algoritmo de Kosaraju para encontrar
    // as componentes fortemente conexas do grafo.
    componentesFortementeConexos(g, 1);

    // Registra o instante final da medição.
    fim = clock();

    // Calcula o tempo total de execução em segundos.
    double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

    // Exibe os resultados do teste do grafo grande.
    printf("\n===== TESTE DE GRAFO GRANDE =====\n");

    // Exibe a quantidade de vértices.
    printf("Vertices: %d\n", g->V);

    // Exibe a quantidade de arestas.
    printf("Arestas: %d\n", g->A);

    // Exibe o tempo total medido.
    printf("Tempo de: %.6f segundos\n", tempo);

    // Libera toda a memória utilizada pelo grafo.
    liberarGrafo(g);
}

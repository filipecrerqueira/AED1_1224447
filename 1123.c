/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 07/12/2026
Objetivo    : dijktra
Dificuldade : Muito Dificil
Uso de IA   : Usei para explicar a logica
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 260
#define INF 1000000000

int grafo[MAXN][MAXN];
int dist[MAXN];
int visitado[MAXN];

int dijkstra(int N, int origem, int destino) {
    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        visitado[i] = 0;
    }
    dist[origem] = 0;

    for (int count = 0; count < N; count++) {
        // Encontra o vértice não visitado com menor distância
        int u = -1, menor = INF;
        for (int i = 0; i < N; i++) {
            if (!visitado[i] && dist[i] < menor) {
                menor = dist[i];
                u = i;
            }
        }

        if (u == -1 || u == destino) break;
        visitado[u] = 1;

        // Relaxa as arestas que saem de u
        for (int v = 0; v < N; v++) {
            if (!visitado[v] && grafo[u][v] != INF) {
                if (dist[u] + grafo[u][v] < dist[v]) {
                    dist[v] = dist[u] + grafo[u][v];
                }
            }
        }
    }

    return dist[destino];
}

int main() {
    int N, M, C, K;

    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4 && (N || M || C || K)) {
        // Inicializa a matriz de custos com infinito
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                grafo[i][j] = INF;
            }
        }

        for (int i = 0; i < M; i++) {
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            // Caso 1: ambas fora da rota -> mão dupla livre
            if (u >= C && v >= C) {
                if (p < grafo[u][v]) {
                    grafo[u][v] = p;
                    grafo[v][u] = p;
                }
            }
            // Caso 2: u fora da rota e v dentro -> só entra na rota (u -> v)
            else if (u >= C && v < C) {
                if (p < grafo[u][v]) grafo[u][v] = p;
            }
            // Caso 3: v fora da rota e u dentro -> só entra na rota (v -> u)
            else if (v >= C && u < C) {
                if (p < grafo[v][u]) grafo[v][u] = p;
            }
            // Caso 4: ambas dentro da rota -> só permite o trecho consecutivo da rota
            else {
                if (v == u + 1 && p < grafo[u][v]) grafo[u][v] = p;
                if (u == v + 1 && p < grafo[v][u]) grafo[v][u] = p;
            }
        }

        printf("%d\n", dijkstra(N, K, C - 1));
    }

    return 0;
}

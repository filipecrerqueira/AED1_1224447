/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 07/12/2026
Objetivo    : Operacao de busca
Dificuldade : Dificil
Uso de IA   : Usei para entender a implementação e a logica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

int adj[50][50];
int visitado[50];
int movimentos;

// DFS conta quantas arestas da árvore de busca são percorridas
void dfs(int u, int V) {
    visitado[u] = 1;

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visitado[v]) {
            movimentos += 2; // 1 movimento para ir de u -> v e 1 para voltar v -> u
            dfs(v, V);
        }
    }
}

int main() {
    int T, inicio, V, A, u, v;

    scanf("%d", &T);

    while (T--) {
        scanf("%d", &inicio);
        scanf("%d %d", &V, &A);

        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < A; i++) {
            scanf("%d %d", &u, &v);
            // Matriz de adjacência já ignora automaticamente arestas duplicadas
            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        movimentos = 0;
        dfs(inicio, V);

        printf("%d\n", movimentos);
    }

    return 0;
}

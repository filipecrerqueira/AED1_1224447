/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : Busca em profundidade
Dificuldade : Dificil
Uso de IA   : como implementar no codigo
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

int adj[26][26];
int visitado[26];
int comp[26];
int tamComp;

// Busca em Profundidade (DFS) para coletar todos os vértices do componente
void dfs(int u, int V) {
    visitado[u] = 1;
    comp[tamComp++] = u;

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visitado[v]) {
            dfs(v, V);
        }
    }
}

// Ordena os vértices do componente em ordem alfabética (Insertion Sort simples)
void ordenaComponente(int *v, int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

int main() {
    int N, V, E;
    char uChar, vChar;

    scanf("%d", &N);

    for (int caso = 1; caso <= N; caso++) {
        scanf("%d %d", &V, &E);

        // Limpa a matriz de adjacências e o vetor de visitados para o novo caso
        memset(adj, 0, sizeof(adj));
        memset(visitado, 0, sizeof(visitado));

        for (int i = 0; i < E; i++) {
            scanf(" %c %c", &uChar, &vChar);
            int u = uChar - 'a';
            int v = vChar - 'a';
            // Grafo não direcionado: marca nos dois sentidos
            adj[u][v] = 1;
            adj[v][u] = 1;
        }

        printf("Case #%d:\n", caso);
        int totalComponentes = 0;

        for (int i = 0; i < V; i++) {
            if (!visitado[i]) {
                totalComponentes++;
                tamComp = 0;

                dfs(i, V);
                ordenaComponente(comp, tamComp);

                for (int j = 0; j < tamComp; j++) {
                    printf("%c,", comp[j] + 'a');
                }
                printf("\n");
            }
        }

        printf("%d connected components\n\n", totalComponentes);
    }

    return 0;
}

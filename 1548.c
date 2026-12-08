
/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 08/12/2026
Objetivo    : Implementar o quicksort para ordenação
Dificuldade : Dificil
Uso de IA   : Ajuda para entender o que tinha q ser ordenado 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

// Comparador para qsort em ordem decrescente
int cmpDecrescente(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

int main() {
    int N, M, original[1005], ordenado[1005];
    scanf("%d", &N);

    while (N--) {
        scanf("%d", &M);
        for (int i = 0; i < M; i++) {
            scanf("%d", &original[i]);
            ordenado[i] = original[i];
        }

        qsort(ordenado, M, sizeof(int), cmpDecrescente);

        int naoMudaram = 0;
        for (int i = 0; i < M; i++) {
            if (original[i] == ordenado[i]) {
                naoMudaram++;
            }
        }

        printf("%d\n", naoMudaram);
    }

    return 0;
}

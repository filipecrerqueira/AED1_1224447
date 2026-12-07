/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 07/12/2026
Objetivo    : Operacao de ponteiros e alocação
Dificuldade : Facil
Uso de IA   : Nao usei
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Aloca espaço para 10 inteiros sem usar colchetes []
    int *X = malloc(10 * sizeof(int));
    int *p;

    // Leitura e substituição usando aritmética de ponteiros
    for (p = X; p < X + 10; p++) {
        scanf("%d", p);
        if (*p <= 0) {
            *p = 1;
        }
    }

    // Impressão usando deslocamento *(X + i)
    for (int i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(X + i));
    }

    free(X);
    return 0;
}

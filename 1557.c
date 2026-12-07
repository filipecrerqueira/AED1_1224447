/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 07/12/2026
Objetivo    : Operacao alocacao de ponteiros 
Dificuldade : medio
Uso de IA   : Nao usei 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

// Conta quantos dígitos tem o maior número da matriz
int contaDigitos(int num) {
    int digitos = 0;
    while (num > 0) {
        num /= 10;
        digitos++;
    }
    return digitos;
}

int main() {
    int N;

    while (scanf("%d", &N) == 1 && N != 0) {
        // 1. Aloca dinamicamente o vetor de ponteiros para as N linhas
        int **M = malloc(N * sizeof(int *));
        for (int i = 0; i < N; i++) {
            // 2. Aloca dinamicamente cada linha com N colunas
            M[i] = malloc(N * sizeof(int));
        }

        // 3. Preenche a matriz: M[i][j] = 2^(i + j)
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                M[i][j] = 1 << (i + j);
            }
        }

        // O maior valor sempre está na última posição: M[N - 1][N - 1]
        int largura = contaDigitos(M[N - 1][N - 1]);

        // 4. Imprime formatado com largura dinâmica (%*d)
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (j == 0)
                    printf("%*d", largura, M[i][j]);
                else
                    printf(" %*d", largura, M[i][j]);
            }
            printf("\n");
        }
        printf("\n");

        // 5. Libera a memória na ordem inversa da alocação
        for (int i = 0; i < N; i++) {
            free(M[i]);
        }
        free(M);
    }

    return 0;
}

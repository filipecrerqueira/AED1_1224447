/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 08/12/2026
Objetivo    :Implementa ideia de ordenação com a hash
Dificuldade : Muito dificil
Uso de IA   : Auxilio para escrever o codigo e entender a logica do problema 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int chave;
    struct cel *seg;
} celula;

// Insere no final da lista encadeada da posição hash
void insereFim(celula **lista, int valor) {
    celula *nova = malloc(sizeof(celula));
    nova->chave = valor;
    nova->seg = NULL;

    if (*lista == NULL) {
        *lista = nova;
    } else {
        celula *p = *lista;
        while (p->seg != NULL) {
            p = p->seg;
        }
        p->seg = nova;
    }
}

void liberaLista(celula *lista) {
    while (lista != NULL) {
        celula *temp = lista;
        lista = lista->seg;
        free(temp);
    }
}

int main() {
    int N, M, C, x;
    scanf("%d", &N);

    for (int caso = 0; caso < N; caso++) {
        if (caso > 0) printf("\n"); // Linha em branco apenas ENTRE os casos

        scanf("%d %d", &M, &C);

        // Cria o vetor de ponteiros da tabela hash
        celula **tabela = malloc(M * sizeof(celula *));
        for (int i = 0; i < M; i++) {
            tabela[i] = NULL;
        }

        for (int i = 0; i < C; i++) {
            scanf("%d", &x);
            int idx = x % M;
            insereFim(&tabela[idx], x);
        }

        for (int i = 0; i < M; i++) {
            printf("%d -> ", i);
            celula *p = tabela[i];
            while (p != NULL) {
                printf("%d -> ", p->chave);
                p = p->seg;
            }
            printf("\\\n");
            liberaLista(tabela[i]);
        }

        free(tabela);
    }

    return 0;
}

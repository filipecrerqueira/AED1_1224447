/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1096
Data        : 07/12/2026
Objetivo    : Operacao de pilha
Dificuldade : Facil
Uso de IA   : Nao usei
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    char c;
    struct cel *seg;
} celula;

void Empilha(char x, celula *p) {
    celula *nova = malloc(sizeof(celula));
    nova->c = x;
    nova->seg = p->seg;
    p->seg = nova;
}

void Desempilha(celula *p) {
    if (p->seg != NULL) {
        celula *q = p->seg;
        p->seg = q->seg;
        free(q);
    }
}

int main() {
    int N;
    char mina[1005];

    // Cria a célula-cabeça da pilha
    celula *p = malloc(sizeof(celula));
    p->seg = NULL;

    scanf("%d", &N);
    while (N--) {
        scanf("%s", mina);
        int diamantes = 0;

        for (int i = 0; mina[i] != '\0'; i++) {
            if (mina[i] == '<') {
                Empilha('<', p);
            } 
            else if (mina[i] == '>' && p->seg != NULL) {
                Desempilha(p);
                diamantes++;
            }
        }

        // Esvazia qualquer '<' que sobrou sem par para o próximo caso
        while (p->seg != NULL) {
            Desempilha(p);
        }

        printf("%d\n", diamantes);
    }

    free(p);
    return 0;
}

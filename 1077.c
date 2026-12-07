/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 24/09/2026
Objetivo    : Operacao posfiza e infixa
Dificuldade : Dificil
Uso de IA   : Usei para entender essa parte de procedencia 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct cel {
    char op;
    struct cel *seg;
} celula;

int precedencia(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void Empilha(char c, celula *p) {
    celula *nova = malloc(sizeof(celula));
    nova->op = c;
    nova->seg = p->seg;
    p->seg = nova;
}

char Desempilha(celula *p) {
    celula *q = p->seg;
    char c = q->op;
    p->seg = q->seg;
    free(q);
    return c;
}

int main() {
    int N;
    char expr[350];

    // Cria a célula-cabeça da pilha
    celula *p = malloc(sizeof(celula));
    p->seg = NULL;

    scanf("%d", &N);
    while (N--) {
        scanf("%s", expr);

        for (int i = 0; expr[i] != '\0'; i++) {
            char c = expr[i];

            if (isalnum(c)) {
                // Operando (letra ou número) vai direto para a saída
                printf("%c", c);
            } 
            else if (c == '(') {
                Empilha(c, p);
            } 
            else if (c == ')') {
                // Desempilha até encontrar o '(' correspondente
                while (p->seg != NULL && p->seg->op != '(') {
                    printf("%c", Desempilha(p));
                }
                if (p->seg != NULL) Desempilha(p); // Remove o '(' sem imprimir
            } 
            else {
                // Operadores: +, -, *, /, ^
                // '^' é associativo à direita (>), os demais à esquerda (>=)
                while (p->seg != NULL && p->seg->op != '(' &&
                      ((c == '^' && precedencia(p->seg->op) > precedencia(c)) ||
                       (c != '^' && precedencia(p->seg->op) >= precedencia(c)))) {
                    printf("%c", Desempilha(p));
                }
                Empilha(c, p);
            }
        }

        // Esvazia e libera o restante da pilha ao fim da expressão
        while (p->seg != NULL) {
            printf("%c", Desempilha(p));
        }
        printf("\n");
    }

    free(p);
    return 0;
}

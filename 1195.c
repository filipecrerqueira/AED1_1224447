/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 07/09/2026
Objetivo    : Operacao posfiza e infixa
Dificuldade : Dificil
Uso de IA   : Usei para entender essa parte de procedencia 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct cel {
    int chave;
    struct cel *esq;
    struct cel *dir;
} no;

typedef no *arvore;

// Cria uma nova folha com o valor k
no *criaNo(int k) {
    no *novo = malloc(sizeof(no));
    novo->chave = k;
    novo->esq = novo->dir = NULL;
    return novo;
}

// Insere recursivamente na BST (menores à esquerda, maiores ou iguais à direita)
arvore insere(arvore r, int k) {
    if (r == NULL) return criaNo(k);
    if (k < r->chave)
        r->esq = insere(r->esq, k);
    else
        r->dir = insere(r->dir, k);
    return r;
}

// Percurso Pré-ordem (r-e-d: raiz, esquerda, direita)
void preOrdem(arvore r) {
    if (r != NULL) {
        printf(" %d", r->chave);
        preOrdem(r->esq);
        preOrdem(r->dir);
    }
}

// Percurso In-ordem (e-r-d: esquerda, raiz, direita)
void inOrdem(arvore r) {
    if (r != NULL) {
        inOrdem(r->esq);
        printf(" %d", r->chave);
        inOrdem(r->dir);
    }
}

// Percurso Pós-ordem (e-d-r: esquerda, direita, raiz)
void posOrdem(arvore r) {
    if (r != NULL) {
        posOrdem(r->esq);
        posOrdem(r->dir);
        printf(" %d", r->chave);
    }
}

// Libera toda a memória da árvore em pós-ordem
void liberaArvore(arvore r) {
    if (r != NULL) {
        liberaArvore(r->esq);
        liberaArvore(r->dir);
        free(r);
    }
}

int main() {
    int C, N, valor;
    scanf("%d", &C);

    for (int caso = 1; caso <= C; caso++) {
        scanf("%d", &N);
        arvore raiz = NULL;

        for (int i = 0; i < N; i++) {
            scanf("%d", &valor);
            raiz = insere(raiz, valor);
        }

        printf("Case %d:\n", caso);
        
        printf("Pre.:");
        preOrdem(raiz);
        printf("\n");

        printf("In..:");
        inOrdem(raiz);
        printf("\n");

        printf("Post:");
        posOrdem(raiz);
        printf("\n\n");

        liberaArvore(raiz);
    }

    return 0;
}

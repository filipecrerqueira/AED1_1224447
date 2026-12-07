/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 07/12/2026
Objetivo    : Operacao posfiza e infixa
Dificuldade : Dificil
Uso de IA   : Usei para entender essa parte de procedencia 
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    char chave;
    struct cel *esq;
    struct cel *dir;
} no;

typedef no *arvore;

// Cria uma nova folha com o caractere k
no *criaNo(char k) {
    no *novo = malloc(sizeof(no));
    novo->chave = k;
    novo->esq = novo->dir = NULL;
    return novo;
}

// Insere recursivamente na BST (ordem alfabética/ASCII)
arvore insere(arvore r, char k) {
    if (r == NULL) return criaNo(k);
    if (k < r->chave)
        r->esq = insere(r->esq, k);
    else if (k > r->chave)
        r->dir = insere(r->dir, k);
    return r;
}

// Busca um caractere na BST (retorna 1 se achou, 0 se não)
int busca(arvore r, char k) {
    if (r == NULL) return 0;
    if (r->chave == k) return 1;
    if (k < r->chave) return busca(r->esq, k);
    return busca(r->dir, k);
}

// Percursos com controle do primeiro elemento para evitar espaço extra
void inOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        inOrdem(r->esq, primeiro);
        if (*primeiro) {
            printf("%c", r->chave);
            *primeiro = 0;
        } else {
            printf(" %c", r->chave);
        }
        inOrdem(r->dir, primeiro);
    }
}

void preOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        if (*primeiro) {
            printf("%c", r->chave);
            *primeiro = 0;
        } else {
            printf(" %c", r->chave);
        }
        preOrdem(r->esq, primeiro);
        preOrdem(r->dir, primeiro);
    }
}

void posOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        posOrdem(r->esq, primeiro);
        posOrdem(r->dir, primeiro);
        if (*primeiro) {
            printf("%c", r->chave);
            *primeiro = 0;
        } else {
            printf(" %c", r->chave);
        }
    }
}

void liberaArvore(arvore r) {
    if (r != NULL) {
        liberaArvore(r->esq);
        liberaArvore(r->dir);
        free(r);
    }
}

int main() {
    char cmd[20], elem;
    arvore raiz = NULL;

    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "I") == 0) {
            scanf(" %c", &elem); // O espaço antes de %c ignora o espaço em branco
            raiz = insere(raiz, elem);
        } 
        else if (strcmp(cmd, "P") == 0) {
            scanf(" %c", &elem);
            if (busca(raiz, elem))
                printf("%c existe\n", elem);
            else
                printf("%c nao existe\n", elem);
        } 
        else if (strcmp(cmd, "INFIXA") == 0) {
            int primeiro = 1;
            inOrdem(raiz, &primeiro);
            printf("\n");
        } 
        else if (strcmp(cmd, "PREFIXA") == 0) {
            int primeiro = 1;
            preOrdem(raiz, &primeiro);
            printf("\n");
        } 
        else if (strcmp(cmd, "POSFIXA") == 0) {
            int primeiro = 1;
            posOrdem(raiz, &primeiro);
            printf("\n");
        }
    }

    liberaArvore(raiz);
    return 0;
}

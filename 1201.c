
/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Arvore
Dificuldade : Medio
Uso de IA   : Usei para entender a logica
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cel {
    int chave;
    struct cel *esq;
    struct cel *dir;
} no;

typedef no *arvore;

no *criaNo(int k) {
    no *novo = malloc(sizeof(no));
    novo->chave = k;
    novo->esq = novo->dir = NULL;
    return novo;
}

arvore insere(arvore r, int k) {
    if (r == NULL) return criaNo(k);
    if (k < r->chave)
        r->esq = insere(r->esq, k);
    else if (k > r->chave)
        r->dir = insere(r->dir, k);
    return r;
}

int busca(arvore r, int k) {
    if (r == NULL) return 0;
    if (r->chave == k) return 1;
    if (k < r->chave) return busca(r->esq, k);
    return busca(r->dir, k);
}

// Encontra o nó com maior chave na subárvore (mais à direita)
no *encontraMaximo(arvore r) {
    while (r->dir != NULL) {
        r = r->dir;
    }
    return r;
}

// Remove o nó com chave k usando o antecessor (maior da subárvore esquerda)
arvore removeNo(arvore r, int k) {
    if (r == NULL) return NULL;

    if (k < r->chave) {
        r->esq = removeNo(r->esq, k);
    } else if (k > r->chave) {
        r->dir = removeNo(r->dir, k);
    } else {
        // Caso 1: sem filhos ou apenas 1 filho
        if (r->esq == NULL) {
            arvore temp = r->dir;
            free(r);
            return temp;
        } else if (r->dir == NULL) {
            arvore temp = r->esq;
            free(r);
            return temp;
        }
        // Caso 2: 2 filhos -> substitui pelo maior da subárvore esquerda
        no *temp = encontraMaximo(r->esq);
        r->chave = temp->chave;
        r->esq = removeNo(r->esq, temp->chave);
    }
    return r;
}

void inOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        inOrdem(r->esq, primeiro);
        if (*primeiro) { printf("%d", r->chave); *primeiro = 0; }
        else { printf(" %d", r->chave); }
        inOrdem(r->dir, primeiro);
    }
}

void preOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        if (*primeiro) { printf("%d", r->chave); *primeiro = 0; }
        else { printf(" %d", r->chave); }
        preOrdem(r->esq, primeiro);
        preOrdem(r->dir, primeiro);
    }
}

void posOrdem(arvore r, int *primeiro) {
    if (r != NULL) {
        posOrdem(r->esq, primeiro);
        posOrdem(r->dir, primeiro);
        if (*primeiro) { printf("%d", r->chave); *primeiro = 0; }
        else { printf(" %d", r->chave); }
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
    char cmd[20];
    int elem;
    arvore raiz = NULL;

    while (scanf("%s", cmd) != EOF) {
        if (strcmp(cmd, "I") == 0) {
            scanf("%d", &elem);
            raiz = insere(raiz, elem);
        } 
        else if (strcmp(cmd, "R") == 0) {
            scanf("%d", &elem);
            raiz = removeNo(raiz, elem);
        } 
        else if (strcmp(cmd, "P") == 0) {
            scanf("%d", &elem);
            if (busca(raiz, elem))
                printf("%d existe\n", elem);
            else
                printf("%d nao existe\n", elem);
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

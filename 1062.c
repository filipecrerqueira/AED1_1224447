/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : Filipe Siqueira e Cerqueira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1062
Data        : 05/12/2026
Objetivo    : Usar pilhas para poder definir rotas
Dificuldade : Medio
Uso de IA   : Entender onde será usado pilhas no problema
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No // Estrutura de dados
{
    int conteudo;
    struct No *prox;

} celula;

void empilhar(int valor, celula *p)
{
    celula *Novo;
    Novo = malloc(sizeof(celula)); // casting de memoria

    if (Novo != NULL)
    {
        Novo->conteudo = valor;
        Novo->prox = p->prox; // posterior da nova vira o posterior da antiga
        p->prox = Novo;       // posterior da antiga vira a nova
    }
}

int Desenpilhar(celula *p)
{
    celula *q = p->prox; // pega um ponteiro pra pegar a proxima de p (cabeça)

    int x = q->conteudo; // pega o conteudo e guarda

    p->prox = q->prox; // pega a proxima de p (cabeça) e liga a proxima de q
    free(q);           // apaga ela

    return x; // retorna o conteudo
}

int main()
{

    celula cabeca;
    celula *p = &cabeca; // inicializa a pilha vazia, somente com a cebeça
    p->prox = NULL;

    int N;

    while (scanf("%d", &N) && N != 0)
    {
        int alvo[N];

        while (1) // esse laço aqui vai ficar esperando a ordem de parada do que encontrei

        {

            scanf("%d", &alvo[0]);
            if (alvo[0] == 0) // condicao de parada que o problema mostrou caso o elemento seja 0
            {
                break;
            }

            for (size_t i = 1; i < N; i++)
            {
                scanf("%d", &alvo[i]);
            }

            // SIMULAÇÂO : aqui vai ser onde vamos testar se a ordem pedida vai funcionar por isso precisamos criar as auxiliares

            int vagaoatual = 1;
            int possivel = 1; // condição de parada

            for (int i = 0; i < N; i++)
            {

                // Empilha ate achar o alvo ou ate acabar a fila
                while (vagaoatual <= N && (p->prox == NULL || p->prox->conteudo != alvo[i]))
                {
                    empilhar(vagaoatual, p);
                    vagaoatual++; // atualizando a "posicao" do vagao
                }

                if (p->prox != NULL && p->prox->conteudo == alvo[i])
                {
                    Desenpilhar(p); // Se dentro da pilha encontrou o alvo no topo desempilha ele
                }
                else
                {
                    possivel = 0; // condição de parada
                    break;        // quebra o while(1)
                }
            }
            if (possivel == 1)
            {
                printf("Yes\n");
            }
            else
            {
                printf("No\n");
            }

            // Limpando a pilha pra proxima volta do while

            while (p->prox != NULL)
            {
                Desenpilhar(p);
            }
        }

        printf("\n");
    }
    return 0;
}

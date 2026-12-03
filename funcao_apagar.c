#include <stdio.h>
#include <stdlib.h>

/* run this program using the console pauser or add your own getch, system("pause") or input loop */

typedef struct No {
    char linha[100];
    struct No *ant;
    struct No *prox;
} Lista;

Lista *cursor = NULL;

Lista *moverCursor(Lista *cursor) {
    int andar;

    if (cursor == NULL) {
        printf("Lista vazia!\n");
        return NULL;
    }

    printf("0 - Cima\n");
    printf("1 - Baixo\n");
    printf("-1 - Sair\n");

    while (1) {
        printf("Movimento: ");

        if (scanf("%d", &andar) != 1) {
            break;
        }

        if (andar == -1) {
            break;
        }

        if (andar == 0) {
            if (cursor->ant != NULL) {
                cursor = cursor->ant;
            } else {
                printf("Já estás na primeira linha!\n");
            }
        }
        else if (andar == 1) {
            if (cursor->prox != NULL) {
                cursor = cursor->prox;
            } else {
                printf("Já estás na última linha!\n");
            }
        }
        else {
            printf("Movimento inválido!\n");
        }
    }

    return cursor;
}

// Função para apagar um função

Lista *apagarLinhaAtual(Lista *cursor, Lista **inicio){

    if(cursor == NULL){
        printf("Nenhuma linha para apagar!\n");
        return NULL;
    }

    Lista *aux = cursor;
    Lista *proximo = aux->prox;

    if(aux->ant != NULL){
        aux->ant->prox = aux->prox;
    }
    else {
        *inicio = aux->prox;
    }

    
    if(aux->prox != NULL){
        aux->prox->ant = aux->ant;
    }

    if(proximo != NULL){
        cursor = proximo;
    }
    else {
        cursor = aux->ant;
    }

    free(aux);

    return cursor;
}
		                       	

int main(int argc, char *argv[]) {
	return 0;
}
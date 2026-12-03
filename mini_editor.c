#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct no {
    char conteudo[100];
    struct no *ant;
    struct no *prox;
} lnh;

typedef struct texto{
    lnh *cabeca;
    lnh *cursor;
    lnh *cauda;
}txt;

typedef struct cursor{
    int pos;
    lnh *linha_atual;
}cursor;

txt *criarTexto(){

txt *novo_texto = (txt *)malloc(sizeof(txt));
    if (novo_texto == NULL) { // verificação da alocação da memoria
        return NULL; 
    }
    // inicialização do texto criado
    novo_texto->cabeca = NULL;
    novo_texto->cauda = NULL;
    novo_texto->cursor = NULL;

    return novo_texto;
}

lnh *criarLinha( char cont[]){
     lnh *nova_linha = malloc(sizeof(lnh));
    if(nova_linha == NULL){ // verificação da alocação da memoria
        return NULL;
    }

    strcpy(nova_linha->conteudo, cont);
    nova_linha->prox = NULL;
    nova_linha->ant = NULL;
    return nova_linha;
}

txt *inserirAntes(txt *t, char cont[]){
    if (t == NULL) return NULL;
    lnh *nova = criarLinha(cont);
    if(nova == NULL) return NULL;

    if (t->cabeca == NULL){ // verificação se o texto esta vazio
        t->cabeca = nova;
        t->cauda = nova;
        t->cursor = nova;
        nova->prox = NULL;
    }else if (t->cursor == t->cabeca){ // inserção caso o cursor esteja na primeira linha
        nova->prox = t->cabeca;
        t->cabeca->ant = nova;
        t->cursor = nova;
        t->cabeca = nova;
    }else { // inserção caso o cursor esteja numa linha do meio ou na ultima linha
        nova->prox = t->cursor;
        t->cursor->ant->prox = nova;
        nova->ant = t->cursor->ant;
        t->cursor->ant= nova;
        t->cursor = nova;
    }

    return t;
}

txt *inserirDepois(txt *t, char cont[]){
    if (t == NULL) return NULL;
    lnh *nova = criarLinha(cont);
    if(nova == NULL) return NULL;

     if (t->cabeca == NULL){
        t->cabeca = nova;
        t->cauda = nova;
        t->cursor = nova;
        nova->prox = NULL;
    }else if (t->cursor == t->cauda){ // caso para adicionar após a ultima linha
        nova->prox = NULL;
        t->cauda->prox= nova;
        nova->ant = t->cauda;
        t->cauda = nova;
        t->cursor = nova;
    }else { // caso geral (incluindo inserção após a primeira linha)
        nova->prox = t->cursor->prox;
        t->cursor->prox->ant = nova;
        nova->ant = t->cursor;
        t->cursor->prox = nova;
        t->cursor = nova;
    }

    return t;
}

txt *inserir(txt *t, int ref, char cont[]){
   if(ref == 0){ //verifica se o cursor esta no inicio da linha
    inserirAntes(t, cont);
   }else if (ref == 1){ // verifica se o cursor esta no final da linha
    inserirDepois(t, cont);
   }else{
    printf("Onde deseja inserir a linha? \n 0. Antes \n 1. Depois");
    scanf("%d", &ref);
    if (ref == 0){
        inserirAntes(t, cont);
    }else{
        inserirDepois(t, cont);
    }
   }

   return t;

}

lnh *moverCima(txt *t){
    if (t == NULL || t->cursor) return NULL;
    if (t->cursor->ant != NULL){ // verifica se a linha anterior existe
        t->cursor = t->cursor->ant;
    }

    return t->cursor;
}

lnh *moverBaixo(txt *t){
    if (t == NULL || t->cursor) return NULL;
    if (t->cursor->prox != NULL){ // verifica se a proxima linha existe
        t->cursor = t->cursor->prox;
    }

    return t->cursor;
}

txt *editarLinha(txt *t, char nov_cont[]){

    if (t == NULL || t->cursor == NULL || nov_cont == NULL){
        return NULL;
    }

    strcpy(t->cursor->conteudo, nov_cont);
    return t;

}

txt *duplicarLinha(txt *t) {
    if (t == NULL || t->cursor == NULL) {
        return t;
    }
    inserirDepois(t, t->cursor->conteudo);
    return t;
}

txt *trocarAdjacentes(txt *t, int ref){
    
}
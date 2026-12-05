#include "mini_editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

// Definicao da estrutura da linha (no duplamente ligado).
struct no {
    char conteudo[100];
    struct no *ant;
    struct no *prox;
};

// Definicao da estrutura do texto com ponteiros de controle.
struct texto {
    lnh *cabeca;
    lnh *cursor;
    lnh *cauda;
};

// Liberta a linha removida caso exista um Undo de remocao pendente ao sobrescrever ou encerrar.
void limparUndoGuardado(UndoSimples *u) {
    if (u != NULL && u->tipo == ULT_REMOCAO && u->linha != NULL) {
        free(u->linha);
        u->linha = NULL;
    }
    if (u != NULL) {
        u->tipo = SEM_OPERACAO;
        u->ant = NULL;
        u->prox = NULL;
        u->cursorAntes = NULL;
        u->cabecaAntes = NULL;
        u->caudaAntes = NULL;
    }
}

static void registarUndo(UndoSimples *u, TipoUndo tipo, lnh *linha, lnh *ant, lnh *prox, txt *t) {
    limparUndoGuardado(u);
    u->tipo = tipo;
    u->linha = linha;
    u->ant = ant;
    u->prox = prox;
    u->cursorAntes = t->cursor;
    u->cabecaAntes = t->cabeca;
    u->caudaAntes = t->cauda;
}

static void desligarLinha(txt *t, lnh *alvo) {
    if (t == NULL || alvo == NULL) return;
    if (alvo->ant != NULL) alvo->ant->prox = alvo->prox;
    else t->cabeca = alvo->prox;
    if (alvo->prox != NULL) alvo->prox->ant = alvo->ant;
    else t->cauda = alvo->ant;
}

static void ligarLinha(txt *t, lnh *alvo, lnh *ant, lnh *prox) {
    if (t == NULL || alvo == NULL) return;
    alvo->ant = ant;
    alvo->prox = prox;
    if (ant != NULL) ant->prox = alvo;
    else t->cabeca = alvo;
    if (prox != NULL) prox->ant = alvo;
    else t->cauda = alvo;
}

static void inserirNoLista(txt *t, lnh *nova, int depois) {
    if (t->cabeca == NULL) {
        t->cabeca = nova;
        t->cauda = nova;
        t->cursor = nova;
    } else if (!depois) {
        ligarLinha(t, nova, t->cursor->ant, t->cursor);
        t->cursor = nova;
    } else {
        ligarLinha(t, nova, t->cursor, t->cursor->prox);
        t->cursor = nova;
    }
}

void lerTexto(char texto[], size_t tamanho) {
    if (fgets(texto, (int)tamanho, stdin) != NULL) {
        texto[strcspn(texto, "\n")] = '\0';
    } else {
        texto[0] = '\0';
    }
}

int lerInteiro(void) {
    char entrada[100];
    char *fim;
    long valor;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) return -1;
    valor = strtol(entrada, &fim, 10);
    if (fim == entrada || (*fim != '\n' && *fim != '\0')) return -1;
    return (int)valor;
}

txt *criarTexto(void) {
    txt *novo_texto = (txt *)malloc(sizeof(txt));
    if (novo_texto == NULL) return NULL;
    novo_texto->cabeca = NULL;
    novo_texto->cauda = NULL;
    novo_texto->cursor = NULL;
    return novo_texto;
}

lnh *criarLinha(char cont[]) {
    if (cont == NULL) return NULL;
    lnh *nova_linha = (lnh *)malloc(sizeof(lnh));
    if (nova_linha == NULL) return NULL;
    snprintf(nova_linha->conteudo, sizeof(nova_linha->conteudo), "%s", cont);
    nova_linha->prox = NULL;
    nova_linha->ant = NULL;
    return nova_linha;
}

txt *inserirAntes(txt *t, UndoSimples *u, char cont[]) {
    if (t == NULL) return NULL;
    lnh *nova = criarLinha(cont);
    if (nova == NULL) return NULL;

    if (u != NULL) {
        registarUndo(u, ULT_INSERCAO, nova, NULL, NULL, t);
    }
    inserirNoLista(t, nova, 0);
    return t;
}

txt *inserirDepois(txt *t, UndoSimples *u, char cont[]) {
    if (t == NULL) return NULL;
    lnh *nova = criarLinha(cont);
    if (nova == NULL) return NULL;

    if (u != NULL) {
        registarUndo(u, ULT_INSERCAO, nova, NULL, NULL, t);
    }
    inserirNoLista(t, nova, 1);
    return t;
}

lnh *moverCima(txt *t) {
    if (t == NULL || t->cursor == NULL) return NULL;
    if (t->cursor->ant != NULL) {
        t->cursor = t->cursor->ant;
    }
    return t->cursor;
}

lnh *moverBaixo(txt *t) {
    if (t == NULL || t->cursor == NULL) return NULL;
    if (t->cursor->prox != NULL) {
        t->cursor = t->cursor->prox;
    }
    return t->cursor;
}

txt *apagarLinhaAtual(txt *t, UndoSimples *u) {
    if (t == NULL || t->cursor == NULL) {
        printf("Nenhuma linha para apagar!\n");
        return t;
    }

    lnh *alvo = t->cursor;
    if (u != NULL) {
        registarUndo(u, ULT_REMOCAO, alvo, alvo->ant, alvo->prox, t);
    }

    desligarLinha(t, alvo);
    t->cursor = (alvo->prox != NULL) ? alvo->prox : alvo->ant;
    printf("Linha apagada!\n");
    return t;
}

txt *editarLinha(txt *t, char nov_cont[]) {
    if (t == NULL || t->cursor == NULL || nov_cont == NULL) return NULL;
    snprintf(t->cursor->conteudo, sizeof(t->cursor->conteudo), "%s", nov_cont);
    return t;
}

txt *duplicarLinha(txt *t, UndoSimples *u) {
    if (t == NULL || t->cursor == NULL) return t;
    char copia[100];
    snprintf(copia, sizeof(copia), "%s", t->cursor->conteudo);
    return inserirDepois(t, u, copia);
}

txt *trocarAdjacentes(txt *t, int ref) {
    if (t == NULL || t->cursor == NULL) return NULL;

    lnh *a = NULL, *b = NULL;
    if (ref == 0) {
        if (t->cursor->ant == NULL) return t;
        a = t->cursor->ant;
        b = t->cursor;
    } else if (ref == 1) {
        if (t->cursor->prox == NULL) return t;
        a = t->cursor;
        b = t->cursor->prox;
    } else {
        return t;
    }

    lnh *antes_a = a->ant;
    lnh *depois_b = b->prox;

    if (antes_a != NULL) antes_a->prox = b;
    else t->cabeca = b;

    if (depois_b != NULL) depois_b->ant = a;
    else t->cauda = a;

    b->ant = antes_a;
    b->prox = a;
    a->ant = b;
    a->prox = depois_b;

    return t;
}

void desfazer(txt *t, UndoSimples *u) {
    if (t == NULL || u == NULL || u->tipo == SEM_OPERACAO) {
        printf("Nenhuma insercao ou remocao para desfazer!\n");
        return;
    }

    if (u->tipo == ULT_INSERCAO) {
        desligarLinha(t, u->linha);
        t->cabeca = u->cabecaAntes;
        t->cauda = u->caudaAntes;
        t->cursor = u->cursorAntes;
        free(u->linha);
        u->linha = NULL;
    } else if (u->tipo == ULT_REMOCAO) {
        ligarLinha(t, u->linha, u->ant, u->prox);
        t->cabeca = u->cabecaAntes;
        t->cauda = u->caudaAntes;
        t->cursor = u->cursorAntes;
        u->linha = NULL;
    }

    u->tipo = SEM_OPERACAO;
    u->ant = NULL;
    u->prox = NULL;
    u->cursorAntes = NULL;
    u->cabecaAntes = NULL;
    u->caudaAntes = NULL;
    printf("Operacao desfeita!\n");
}

void mostrarTexto(txt *t) {
    if (t == NULL || t->cabeca == NULL) {
        printf("\nEditor vazio!\n");
        return;
    }

    int numero = 1;
    printf("\n========== TEXTO ==========\n");
    for (lnh *aux = t->cabeca; aux != NULL; aux = aux->prox) {
        printf("%d. %s %s\n", numero++, (aux == t->cursor) ? "->" : "  ", aux->conteudo);
    }
    printf("===========================\n");
}
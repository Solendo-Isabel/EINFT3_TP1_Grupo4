
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =====================================================
   1. ESTRUTURA DA LISTA PRINCIPAL (EDITOR DE TEXTO)
   ===================================================== */

typedef struct No {
    char linha[100];

    struct No *ant;
    struct No *prox;

} Lista;


/* =====================================================
   2. IDENTIFICACAO DAS OPERACOES
   ===================================================== */

typedef enum {
    INSERIR_ANTES = 1,
    INSERIR_DEPOIS,
    MOVER_CIMA,
    MOVER_BAIXO,
    APAGAR,
    EDITAR,
    DUPLICAR,
    TROCAR
} Operacao;


/* =====================================================
   3. ESTRUTURA DO HISTORICO
   Cada no representa uma operacao realizada.
   ===================================================== */

typedef struct Registo {

    Operacao funcao;

    // Nos afetados pela operacao
    Lista *no1;
    Lista *no2;

    // Posicoes anteriores dos nos
    Lista *ant1;
    Lista *prox1;

    Lista *ant2;
    Lista *prox2;

    // Conteudo anterior e posterior
    char conteudoAntes[100];
    char conteudoDepois[100];

    // Posicao do cursor
    Lista *cursorAntes;
    Lista *cursorDepois;

    // Inicio da lista antes e depois
    Lista *inicioAntes;
    Lista *inicioDepois;

    // Ligacoes da lista de historico
    struct Registo *ant;
    struct Registo *prox;

} Historico;


/* =====================================================
   4. CONTROLO DO HISTORICO
   ===================================================== */

typedef struct {

    Historico *primeiro;
    Historico *ultimo;

    // Ultima operacao que ainda pode ser desfeita
    Historico *atual;

} ControleHistorico;


/* =====================================================
   5. VARIAVEIS GLOBAIS DO EDITOR
   ===================================================== */

Lista *inicio = NULL;
Lista *cursor = NULL;

ControleHistorico historico = {NULL, NULL, NULL};


/* =====================================================
   6. FUNCOES AUXILIARES
   ===================================================== */

// Le uma linha de texto sem deixar o '\n' no conteudo.
void lerTexto(char texto[]) {

    if (fgets(texto, 100, stdin) != NULL) {

        texto[strcspn(texto, "\n")] = '\0';

    } else {

        texto[0] = '\0';
    }
}


// Le um numero inteiro.
int lerInteiro() {

    char entrada[100];
    char *fim;
    long valor;

    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return -1;
    }

    valor = strtol(entrada, &fim, 10);

    if (fim == entrada || (*fim != '\n' && *fim != '\0')) {
        return -1;
    }

    return (int) valor;
}


// Cria um novo no da lista principal.
Lista *criarNo(char texto[]) {

    Lista *novo = malloc(sizeof(Lista));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return NULL;
    }

    strcpy(novo->linha, texto);

    novo->ant = NULL;
    novo->prox = NULL;

    return novo;
}


/* =====================================================
   7. CRIAR UM REGISTO DO HISTORICO
   ===================================================== */

Historico *criarRegisto(Operacao funcao) {

    Historico *novo = malloc(sizeof(Historico));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return NULL;
    }

    novo->funcao = funcao;

    novo->no1 = NULL;
    novo->no2 = NULL;

    novo->ant1 = NULL;
    novo->prox1 = NULL;

    novo->ant2 = NULL;
    novo->prox2 = NULL;

    novo->conteudoAntes[0] = '\0';
    novo->conteudoDepois[0] = '\0';

    novo->cursorAntes = NULL;
    novo->cursorDepois = NULL;

    novo->inicioAntes = NULL;
    novo->inicioDepois = NULL;

    novo->ant = NULL;
    novo->prox = NULL;

    return novo;
}


/* =====================================================
   8. DESCARTAR HISTORICO FUTURO
   Quando fazemos Undo e depois uma nova operacao,
   as operacoes que estavam a frente deixam de valer.
   ===================================================== */

// Verifica se um no pertence atualmente ao texto.
int noEstaNaLista(Lista *no) {

    Lista *aux = inicio;

    while (aux != NULL) {

        if (aux == no) {
            return 1;
        }

        aux = aux->prox;
    }

    return 0;
}


void descartarHistoricoFuturo() {

    Historico *aux;

    if (historico.atual == historico.ultimo) {
        return;
    }

    // Se atual for NULL, descartamos todo o historico.
    aux = (historico.atual != NULL)
          ? historico.atual->prox
          : historico.primeiro;

    while (aux != NULL) {

        Historico *temp = aux->prox;

        /*
           Se uma insercao ou duplicacao foi desfeita,
           o no correspondente esta fora da lista principal.

           Como estamos a eliminar esse historico, podemos
           libertar o no que ja nao sera recuperado.
        */

        if (aux->funcao == INSERIR_ANTES ||
            aux->funcao == INSERIR_DEPOIS ||
            aux->funcao == DUPLICAR) {

            if (aux->no1 != NULL &&
                !noEstaNaLista(aux->no1)) {

                free(aux->no1);
            }
        }

        free(aux);

        aux = temp;
    }

    if (historico.atual != NULL) {

        historico.atual->prox = NULL;
        historico.ultimo = historico.atual;

    } else {

        historico.primeiro = NULL;
        historico.ultimo = NULL;
    }
}


/* =====================================================
   9. REGISTAR UMA OPERACAO
   ===================================================== */

void registarHistorico(Historico *novo) {

    if (novo == NULL) {
        return;
    }

    // Eliminar o futuro caso tenha ocorrido Undo.
    descartarHistoricoFuturo();

    // Inserir o novo registo no final.
    if (historico.primeiro == NULL) {

        historico.primeiro = novo;
        historico.ultimo = novo;

    } else {

        novo->ant = historico.ultimo;

        historico.ultimo->prox = novo;

        historico.ultimo = novo;
    }

    // A operacao mais recente passa a ser a atual.
    historico.atual = novo;
}


// Guarda o estado final de uma operacao.
void finalizarRegisto(Historico *novo) {

    if (novo == NULL) {
        return;
    }

    novo->cursorDepois = cursor;
    novo->inicioDepois = inicio;

    registarHistorico(novo);
}


/* =====================================================
   10. LIGAR E DESLIGAR NOS DA LISTA PRINCIPAL
   ===================================================== */

// Desliga um no sem libertar a memoria.
void desligarNo(Lista *no) {

    if (no == NULL) {
        return;
    }

    if (no->ant != NULL) {
        no->ant->prox = no->prox;
    } else {
        inicio = no->prox;
    }

    if (no->prox != NULL) {
        no->prox->ant = no->ant;
    }

    // Mantemos os ponteiros do no guardados.
}


// Recoloca um no na sua posicao original.
void ligarNo(Lista *no, Lista *ant, Lista *prox) {

    if (no == NULL) {
        return;
    }

    no->ant = ant;
    no->prox = prox;

    if (ant != NULL) {
        ant->prox = no;
    } else {
        inicio = no;
    }

    if (prox != NULL) {
        prox->ant = no;
    }
}


/* =====================================================
   11. INSERIR ANTES DO CURSOR
   ===================================================== */

void inserirAntes() {

    char texto[100];

    printf("Conteudo da nova linha: ");
    lerTexto(texto);

    Lista *novo = criarNo(texto);

    if (novo == NULL) {
        return;
    }

    Historico *reg = criarRegisto(INSERIR_ANTES);

    if (reg == NULL) {
        free(novo);
        return;
    }

    // Guardar estado anterior.
    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = novo;

    if (cursor == NULL) {

        // Lista vazia.
        inicio = novo;

    } else {

        Lista *ant = cursor->ant;

        novo->ant = ant;
        novo->prox = cursor;

        cursor->ant = novo;

        if (ant != NULL) {
            ant->prox = novo;
        } else {
            inicio = novo;
        }
    }

    // O cursor passa para a nova linha.
    cursor = novo;

    reg->ant1 = novo->ant;
    reg->prox1 = novo->prox;

    strcpy(reg->conteudoDepois, novo->linha);

    finalizarRegisto(reg);
}


/* =====================================================
   12. INSERIR DEPOIS DO CURSOR
   ===================================================== */

void inserirDepois() {

    char texto[100];

    printf("Conteudo da nova linha: ");
    lerTexto(texto);

    Lista *novo = criarNo(texto);

    if (novo == NULL) {
        return;
    }

    Historico *reg = criarRegisto(INSERIR_DEPOIS);

    if (reg == NULL) {
        free(novo);
        return;
    }

    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = novo;

    if (cursor == NULL) {

        inicio = novo;

    } else {

        Lista *prox = cursor->prox;

        novo->ant = cursor;
        novo->prox = prox;

        cursor->prox = novo;

        if (prox != NULL) {
            prox->ant = novo;
        }
    }

    cursor = novo;

    reg->ant1 = novo->ant;
    reg->prox1 = novo->prox;

    strcpy(reg->conteudoDepois, novo->linha);

    finalizarRegisto(reg);
}


/* =====================================================
   13. MOVER O CURSOR
   Cada movimento e uma operacao independente.
   ===================================================== */

Lista *moverCursor(Lista *cursorAtual) {

    int andar;

    if (cursorAtual == NULL) {
        printf("Lista vazia!\n");
        return NULL;
    }

    printf("0 - Cima\n");
    printf("1 - Baixo\n");
    printf("-1 - Sair\n");

    while (1) {

        printf("Movimento: ");
        andar = lerInteiro();

        if (andar == -1) {
            break;
        }

        Lista *destino = cursorAtual;

        if (andar == 0) {

            if (cursorAtual->ant != NULL) {
                destino = cursorAtual->ant;
            } else {
                printf("Ja estas na primeira linha!\n");
            }

        } else if (andar == 1) {

            if (cursorAtual->prox != NULL) {
                destino = cursorAtual->prox;
            } else {
                printf("Ja estas na ultima linha!\n");
            }

        } else {

            printf("Movimento invalido!\n");
            continue;
        }

        // So registamos se houve movimento.
        if (destino != cursorAtual) {

            Historico *reg = criarRegisto(
                andar == 0 ? MOVER_CIMA : MOVER_BAIXO
            );

            if (reg == NULL) {
                continue;
            }

            reg->cursorAntes = cursorAtual;
            reg->inicioAntes = inicio;

            cursorAtual = destino;
            cursor = cursorAtual;

            finalizarRegisto(reg);
        }
    }

    return cursorAtual;
}


/* =====================================================
   14. APAGAR A LINHA ATUAL
   IMPORTANTE: nao utilizamos free() aqui.
   O no precisa de ser conservado para o Undo.
   ===================================================== */

void apagarLinhaAtual() {

    if (cursor == NULL) {
        printf("Nenhuma linha para apagar!\n");
        return;
    }

    Historico *reg = criarRegisto(APAGAR);

    if (reg == NULL) {
        return;
    }

    Lista *aux = cursor;

    // Guardar informacoes antes da eliminacao.
    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = aux;

    reg->ant1 = aux->ant;
    reg->prox1 = aux->prox;

    strcpy(reg->conteudoAntes, aux->linha);

    // Desligar o no da lista principal.
    desligarNo(aux);

    // Atualizar o cursor.
    if (aux->prox != NULL) {
        cursor = aux->prox;
    } else {
        cursor = aux->ant;
    }

    finalizarRegisto(reg);

    printf("Linha apagada!\n");
}


/* =====================================================
   15. EDITAR A LINHA ATUAL
   ===================================================== */

void editarLinha() {

    if (cursor == NULL) {
        printf("Nenhuma linha selecionada!\n");
        return;
    }

    char texto[100];

    printf("Novo conteudo: ");
    lerTexto(texto);

    Historico *reg = criarRegisto(EDITAR);

    if (reg == NULL) {
        return;
    }

    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = cursor;

    strcpy(reg->conteudoAntes, cursor->linha);

    strcpy(cursor->linha, texto);

    strcpy(reg->conteudoDepois, cursor->linha);

    finalizarRegisto(reg);
}


/* =====================================================
   16. DUPLICAR A LINHA ATUAL
   A copia sera inserida depois do cursor.
   ===================================================== */

void duplicarLinha() {

    if (cursor == NULL) {
        printf("Nenhuma linha para duplicar!\n");
        return;
    }

    Lista *novo = criarNo(cursor->linha);

    if (novo == NULL) {
        return;
    }

    Historico *reg = criarRegisto(DUPLICAR);

    if (reg == NULL) {
        free(novo);
        return;
    }

    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = novo;

    Lista *prox = cursor->prox;

    novo->ant = cursor;
    novo->prox = prox;

    cursor->prox = novo;

    if (prox != NULL) {
        prox->ant = novo;
    }

    cursor = novo;

    reg->ant1 = novo->ant;
    reg->prox1 = novo->prox;

    strcpy(reg->conteudoDepois, novo->linha);

    finalizarRegisto(reg);
}


/* =====================================================
   17. TROCAR DOIS NOS ADJACENTES
   ===================================================== */

void trocarNos(Lista *a, Lista *b) {

    if (a == NULL || b == NULL) {
        return;
    }

    Lista *ant;
    Lista *prox;

    // Verificar se a esta antes de b.
    if (a->prox == b) {

        ant = a->ant;
        prox = b->prox;

        if (ant != NULL) {
            ant->prox = b;
        } else {
            inicio = b;
        }

        if (prox != NULL) {
            prox->ant = a;
        }

        b->ant = ant;
        b->prox = a;

        a->ant = b;
        a->prox = prox;

    }

    // Verificar se b esta antes de a.
    else if (b->prox == a) {

        ant = b->ant;
        prox = a->prox;

        if (ant != NULL) {
            ant->prox = a;
        } else {
            inicio = a;
        }

        if (prox != NULL) {
            prox->ant = b;
        }

        a->ant = ant;
        a->prox = b;

        b->ant = a;
        b->prox = prox;
    }
}


// Troca o cursor atual com o proximo no.
void trocarLinhas() {

    if (cursor == NULL || cursor->prox == NULL) {
        printf("Nao existe linha seguinte para trocar!\n");
        return;
    }

    Historico *reg = criarRegisto(TROCAR);

    if (reg == NULL) {
        return;
    }

    Lista *a = cursor;
    Lista *b = cursor->prox;

    reg->cursorAntes = cursor;
    reg->inicioAntes = inicio;

    reg->no1 = a;
    reg->no2 = b;

    reg->ant1 = a->ant;
    reg->prox1 = a->prox;

    reg->ant2 = b->ant;
    reg->prox2 = b->prox;

    trocarNos(a, b);

    // O cursor continua a apontar para o mesmo no.
    finalizarRegisto(reg);
}


/* =====================================================
   18. DESFAZER OPERACOES
   O Undo comeca sempre em historico.atual.
   ===================================================== */

void desfazer() {

    if (historico.atual == NULL) {
        printf("Nao existem operacoes para desfazer!\n");
        return;
    }

    Historico *reg = historico.atual;

    switch (reg->funcao) {

        case INSERIR_ANTES:
        case INSERIR_DEPOIS:
        case DUPLICAR:

            /*
               Para desfazer uma insercao ou duplicacao,
               desligamos o no que foi criado.

               Nao libertamos a memoria, porque o no
               permanece guardado no historico.
            */

            desligarNo(reg->no1);

            break;


        case APAGAR:

            /*
               Recuperamos o no apagado, utilizando
               os enderecos guardados antes da remocao.
            */

            ligarNo(
                reg->no1,
                reg->ant1,
                reg->prox1
            );

            break;


        case EDITAR:

            // Recuperar o conteudo anterior.
            strcpy(
                reg->no1->linha,
                reg->conteudoAntes
            );

            break;


        case MOVER_CIMA:
        case MOVER_BAIXO:

            // Restaurar a posicao anterior do cursor.
            break;


        case TROCAR:

            /*
               Trocar novamente os mesmos nos.
               A troca e a sua propria inversa.
            */

            trocarNos(reg->no1, reg->no2);

            break;
    }

    // Restaurar o inicio e o cursor anteriores.
    inicio = reg->inicioAntes;
    cursor = reg->cursorAntes;

    // Recuar no historico.
    historico.atual = reg->ant;

    printf("Operacao desfeita com sucesso!\n");
}


/* =====================================================
   19. MOSTRAR O TEXTO DO EDITOR
   ===================================================== */

void mostrarTexto() {

    Lista *aux = inicio;

    int numero = 1;

    if (inicio == NULL) {
        printf("\nEditor vazio!\n");
        return;
    }

    printf("\n========== TEXTO ==========\n");

    while (aux != NULL) {

        printf("%d. ", numero);

        if (aux == cursor) {
            printf("-> ");
        } else {
            printf("   ");
        }

        printf("%s\n", aux->linha);

        aux = aux->prox;
        numero++;
    }

    printf("===========================\n");
}


/* =====================================================
   20. MOSTRAR O HISTORICO
   ===================================================== */

void mostrarHistorico() {

    Historico *aux = historico.primeiro;

    printf("\n========= HISTORICO =========\n");

    if (aux == NULL) {
        printf("Historico vazio!\n");
        return;
    }

    while (aux != NULL) {

        printf("Operacao: %d", aux->funcao);

        if (aux == historico.atual) {
            printf("  <-- ATUAL");
        }

        printf("\n");

        aux = aux->prox;
    }

    printf("=============================\n");
}


/* =====================================================
   21. MENU PRINCIPAL
   ===================================================== */

int main() {

    int opcao;

    do {

        printf("\n========== EDITOR ==========\n");

        printf("1 - Inserir antes\n");
        printf("2 - Inserir depois\n");
        printf("3 - Mover cursor\n");
        printf("4 - Apagar linha\n");
        printf("5 - Editar linha\n");
        printf("6 - Duplicar linha\n");
        printf("7 - Trocar linhas adjacentes\n");
        printf("8 - Undo\n");
        printf("9 - Mostrar texto\n");
        printf("10 - Mostrar historico\n");
        printf("0 - Sair\n");

        printf("Opcao: ");

        opcao = lerInteiro();

        switch (opcao) {

            case 1:
                inserirAntes();
                break;

            case 2:
                inserirDepois();
                break;

            case 3:
                cursor = moverCursor(cursor);
                break;

            case 4:
                apagarLinhaAtual();
                break;

            case 5:
                editarLinha();
                break;

            case 6:
                duplicarLinha();
                break;

            case 7:
                trocarLinhas();
                break;

            case 8:
                desfazer();
                break;

            case 9:
                mostrarTexto();
                break;

            case 10:
                mostrarHistorico();
                break;

            case 0:
                printf("A terminar o editor...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

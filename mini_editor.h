#include <stddef.h>
// Assinatura da estrutura da linha (no da lista duplamente ligada).
typedef struct no lnh;

// Assinatura da estrutura principal do texto (cabeca, cursor e cauda).
typedef struct texto txt;

// Tipo da ultima operacao reversivel (insercao ou remocao).
typedef enum {
    SEM_OPERACAO = 0,
    ULT_INSERCAO,
    ULT_REMOCAO
} TipoUndo;

// Assinatura da estrutura do Undo simples (ultima insercao ou remocao).
typedef struct undo_simples UndoSimples;

// Definicao da estrutura do Undo simples para insercao ou remocao.
struct undo_simples {
    TipoUndo tipo;
    lnh *linha;
    lnh *ant;
    lnh *prox;
    lnh *cursorAntes;
    lnh *cabecaAntes;
    lnh *caudaAntes;
};

// Aloca e inicializa uma nova estrutura de texto vazia.
txt *criarTexto(void);

// Aloca e inicializa uma nova linha com o conteudo fornecido.
lnh *criarLinha(char cont[]);

// Insere uma nova linha imediatamente antes do cursor e move o cursor para ela.
txt *inserirAntes(txt *t, UndoSimples *u, char cont[]);

// Insere uma nova linha imediatamente depois do cursor e move o cursor para ela.
txt *inserirDepois(txt *t, UndoSimples *u, char cont[]);

// Move o cursor uma linha acima (em direcao a cabeca).
lnh *moverCima(txt *t);

// Move o cursor uma linha abaixo (em direcao a cauda).
lnh *moverBaixo(txt *t);

// Apaga a linha atual sob o cursor e guarda o registo para desfazer se necessario.
txt *apagarLinhaAtual(txt *t, UndoSimples *u);

// Substitui o conteudo da linha atual sob o cursor.
txt *editarLinha(txt *t, char nov_cont[]);

// Duplica a linha atual inserindo uma copia logo apos o cursor.
txt *duplicarLinha(txt *t, UndoSimples *u);

// Troca a linha atual com a linha anterior ou seguinte conforme ref.
txt *trocarAdjacentes(txt *t, int ref);

// Desfaz apenas a ultima operacao de insercao ou remocao.
void desfazer(txt *t, UndoSimples *u);

// Imprime todas as linhas do texto numeradas e destaca a posicao do cursor.
void mostrarTexto(txt *t);

// Liberta memoria de uma linha removida guardada no Undo quando descartada.
void limparUndoGuardado(UndoSimples *u);

// Le uma linha de texto da entrada padrao removendo a quebra de linha final.
void lerTexto(char texto[], size_t tamanho);

// Le e valida um numero inteiro da entrada padrao, retornando -1 se invalido.
int lerInteiro(void);




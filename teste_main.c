#include "mini_editor.h"
#include <stdio.h>
#include <stdlib.h>


int main(void) {
    txt *editor = criarTexto();
    UndoSimples undo = {SEM_OPERACAO, NULL, NULL, NULL, NULL, NULL, NULL};

    if (editor == NULL) {
        printf("Erro ao criar o editor.\n");
        return 1;
    }

    inserirDepois(editor, &undo, "Primeira linha");
    inserirDepois(editor, &undo, "Segunda linha");
    inserirAntes(editor, &undo, "Linha antes do cursor");
    mostrarTexto(editor);

    desfazer(editor, &undo);
    mostrarTexto(editor);

    editarLinha(editor, "Segunda linha alterada");
    duplicarLinha(editor, &undo);
    trocarAdjacentes(editor, 0);
    mostrarTexto(editor);

    apagarLinhaAtual(editor, &undo);
    desfazer(editor, &undo);
    mostrarTexto(editor);

    limparUndoGuardado(&undo);
    free(editor);
    return 0;
}
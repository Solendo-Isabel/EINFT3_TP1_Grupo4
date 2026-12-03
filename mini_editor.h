// assinatura da estrutura linha
typedef struct no lnh;

// assinatura da estrutura texto
typedef struct texto txt;

// estrutura cursor
typedef struct cursor cursor;

//criar texto
void criarTexto();

// criar linha
lnh *criarLinha( char cont[]);

//função inserir de acordo a posição do cursor
txt *inserir(txt *t, int ref, char cont[]);

//função de inserir linha Antes
txt *inserirAntes(txt *t, char cont[]);

//função inserir linha Depois
txt *inserirDepois(txt *t, char cont[]);

//função editar linha
txt *editarLinha(txt *t, char nov_cont[]);

//função mover cursor para cima
lnh *moverCima(txt *t);

//função mover cursor para baixo
lnh *moverBaixo(txt *t);

// função para duplicar linha 
txt *duplicarLinha(txt *t);

// função para trocar duas linhas
txt *trocarAdjacentes(txt *t, int ref);




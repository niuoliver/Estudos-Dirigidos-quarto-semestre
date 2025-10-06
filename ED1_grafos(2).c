#include <stdlib.h>
#include <stdio.h>

#define MAX_SIZE 20

//implementação da estrutura dos arquivos--------
typedef struct arquivo{
    int id; //identificador numérico do arquivo.
    char nome[20]; //nome do arquivo com extensão.
}arquivo;
//-----------------------------------------------

//implementaçaõ de árvore AVL--------------------
typedef struct Nodo{
    int altura; //altura do nodo na árvore.
    arquivo file; //elemento armazenado no nodo.
    struct Nodo *esq; //filho esquerdo. 
    struct Nodo *dir; //filho direito.
}Nodo;
//-----------------------------------------------

//implementação de uma fila para operações de percurso
typedef struct fila{
    Nodo *arquivos[MAX_SIZE];
    int inicio;
    int fim;
}fila;

void initFila(fila *fila){
    fila->inicio=0;
    fila->fim=-1;
}

int vaziaFila(fila *fila){
    return (fila->inicio > fila->fim);
}

void enfileira(fila *fila, Nodo *no){
    fila->fim++;
    fila->arquivos[fila->fim]=no;
}

Nodo *desenfila(fila *fila){
    Nodo *saida=fila->arquivos[fila->inicio];
    fila->inicio++;
    return saida;
}
//-----------------------------------------------

//cria arquivo a ser armazenado na árvore--------
arquivo criaArquivo(){
    arquivo file;
    printf("Insira o nome do arquivo(com extensão): ");
    scanf("%19s", file.nome);
    printf("Insira o identificador desse arquivo(somente números): ");
    scanf("%d", &file.id);
    return file;
}
//-----------------------------------------------

//obtem altura de um nó--------------------------
int altura(Nodo *no){
    return (no==NULL) ? -1 : no->altura; //retorna -1, no==NULL, senão, retoran no->altura.
}
//-----------------------------------------------

//atualiza altura do nó--------------------------
void attAlt(Nodo *no){
    if(no!=NULL){
        int he = altura(no->esq); //altura do filho esquerdo.
        int hd = altura(no->dir); //altura do filho direito.
        no->altura = (he>hd?he:hd) + 1; //se he>he, altura = he+1, senão, altura = hd+1.
    }
}
//-----------------------------------------------

//calculo do fator de balancemento---------------
int Bfactor(Nodo *no){
    return (no==NULL) ? 0 : altura(no->esq) - altura(no->dir); //se no==NULL, retorna 0, senão, retorna diferença de altura entre filhos esquerdo e direito.
}
//-----------------------------------------------

//rotação simples à esquerda---------------------
Nodo *rotEsq(Nodo *no){
    Nodo *z = no->dir;
    Nodo *T2=z->esq;

    //realiza a rotação.
    z->esq=no;
    no->dir=T2;

    //atualiza as alturas.
    attAlt(no);
    attAlt(z);

    //retorna nova raiz.
    return z;
}
//-----------------------------------------------

//rotação simples à direita----------------------
Nodo *rotDir(Nodo *no){
    Nodo *u=no->esq;
    Nodo *T2=u->dir;

    //realiza a rotação.
    u->dir=no;
    no->esq=T2;

    //atualiza as alturas.
    attAlt(no);
    attAlt(u);

    //retorna nova raiz.
    return u;
}
//-----------------------------------------------

//rotação dupla à esquerda-----------------------
Nodo *rotDoubleEsq(Nodo *no){
    no->dir = rotDir(no->dir);
    return rotEsq(no);
}
//----------------------------------------------

//rotação dupla à esquerda-----------------------
Nodo *rotDoubleDir(Nodo *no){
    no->esq = rotEsq(no->esq);
    return rotDir(no);
}
//-----------------------------------------------

//balanceia um nó seguindo as normas AVL---------
Nodo *balanco(Nodo *no){
    attAlt(no);
    int fb = Bfactor(no);

    if(fb>1){ //mais pesado à esquerda.
        if(Bfactor(no->esq)>=0){return rotDir(no);}
        else{return rotDoubleDir(no);}
    }else if(fb<-1){ //mais pesado à direita.
        if(Bfactor(no->dir)<=0){return rotEsq(no);}
        else{return rotDoubleEsq(no);}
    }

    return no; //agora balanceado.
}
//-----------------------------------------------

//cria novo nó na árvore-------------------------
Nodo *NovoNo(arquivo file){
    Nodo *no=(Nodo*)malloc(sizeof(Nodo)); //alocação dinâmica de espaço na memória para endereçar o ponteiro.
    no->file=file;
    no->altura=0; //altura zero como padrão inicial antes do balancemento.
    no->esq = no->dir = NULL;
    return no;
}
//-----------------------------------------------

//inserçaõ de um novo Nó-------------------------
Nodo *inserir(Nodo *raiz, arquivo file){
    if(raiz==NULL){return NovoNo(file);} //caso base

    if(file.id < raiz->file.id){
        raiz->esq = inserir(raiz->esq, file);
    }else if(file.id > raiz->file.id){
        raiz->dir = inserir(raiz->dir, file);
    }else{
        return raiz; //nodo já exixste.
    }
    //printf("Nó iserido com sucesso.\n");
    return balanco(raiz);
}
//-----------------------------------------------

//encontra o nó de menor identificador-----------
/*essa função será necessária pois o menor valor da suárvore direita
irá substituir o valor removido caso o este tenha dois filhos.*/
Nodo *minimo(Nodo *no){
    Nodo *atual = no;
    while(atual->esq!=NULL){
        atual = atual->esq;
    }
    return atual;
}
//-----------------------------------------------

//remoção de um nó-------------------------------
Nodo *remover(Nodo *raiz, int id){
    if(raiz==NULL){return raiz;}

    Nodo *atual = raiz;
    Nodo *pai = NULL;

    //encontra o nó a ser removido.
    while(atual!=NULL && atual->file.id!=id){
        pai = atual;
        if(id < atual->file.id){ //se id< , anda para a esquerda.
            atual = atual->esq;
        }else{ //se id>, anda para a direita.
            atual = atual->dir;
        }
    }
    //se o valor não for encontrado.
    if(atual==NULL){return raiz;}

    //caso 1 - Nó a ser removido é folha. libera a memória e retorna NULL
    if(atual->esq==NULL && atual->dir==NULL){
        if(atual!=raiz){
            if(pai->esq==atual){pai->esq=NULL;}
            else{pai->dir=NULL;}
        }else{
            raiz = NULL;
        }
        free(atual);
    }
    //Caso 2 - Nó com um filho. Substitui o nó a ser removido pelo seu filho.
    else if(atual->esq==NULL || atual->dir==NULL){
        Nodo *filho = (atual->esq) ? atual->esq : atual->dir; //se existe filho a esquerda, filho = esquerda, senão filho = direita.
        if(atual!=raiz){
            if(atual==pai->esq){pai->esq = filho;}
            else{pai->dir=filho;}
        }else{
            raiz = filho;
        }
        free(atual);
    }
    //Caso 3 - Nó com dois filhos. Encontra um sucessor adequado, copia o valor no lugar e remove o atual.
    else{
        Nodo *sucessorPai = atual;
        Nodo *sucessor = atual->dir;

        //encotra o menor valor da subárvore direita.
        while(sucessor->esq!=NULL){
            sucessorPai = sucessor;
            sucessor = sucessor->esq;
        }
        if(sucessorPai!=atual){sucessorPai->esq = sucessor->dir;}
        else{sucessorPai->dir = sucessor->dir;}

        atual->file = sucessor->file;
        free(sucessor);
    }
    //se a árvore ficou vazia após a remoção.
    if(raiz==NULL){return raiz;}

    //atualiza altura e rebalanceia a árvore.
    return balanco(raiz);
}

//-----------------------------------------------

//impressão em larguta---------------------------
void imprime(Nodo *raiz){
    if(raiz==NULL){return;}
    fila fila;
    initFila(&fila);
    enfileira(&fila, raiz);

    while(!vaziaFila(&fila)){
        Nodo *atual = desenfila(&fila);
        printf("Arquivo %s, identificador %d.\n", atual->file.nome, atual->file.id);
        if(atual->esq){enfileira(&fila, atual->esq);}
        if(atual->dir){enfileira(&fila, atual->dir);}
    }    
}
//-----------------------------------------------

//busca em pré-ordem(não recursiva)--------------
Nodo *busca(Nodo *raiz, int id){
    Nodo *atual = raiz;
    while(atual!=NULL){
        if(atual->file.id == id){
            return atual;
        }else if(atual->file.id > id){
            atual = atual->esq;
        }else{
            atual = atual->dir;
        }
    }
    return NULL; //valor não encontrado.
}
//-----------------------------------------------

//libera memória ao encerrar---------------------
void liberaMemoria(Nodo *raiz){
    if(raiz==NULL){return;}
    liberaMemoria(raiz->esq);
    liberaMemoria(raiz->dir);
    free(raiz);
}
//-----------------------------------------------

int main(){
    Nodo *raiz = NULL;
    arquivo file;
    int op, id;
    while(1){
        printf("Escolha uma das opções a seguir.\n[1]. inserir arquivo.\n[2]. remover arquivo.\n[3]. buscar arquivo.\n[4]. impressão em largura.\n[0]. sair.\n");
        scanf("%d", &op);
        switch (op)
        {
        case 0:
        liberaMemoria(raiz);
            return 0;
        case 1:
        //inserção.
            file=criaArquivo();
            raiz=inserir(raiz, file);
            printf("Nó inserido com sucesso.");
            break;
        case 2:
        //remoção.
            printf("Insira a id do arquivo a ser removido: ");
            scanf("%d", &id);
            raiz=remover(raiz, id);
            break;
        case 3:
        //busca.
            printf("Insira a id do arquivo buscado: ");
            scanf("%d", &id);
            Nodo *buscado=busca(raiz, id);
            if(buscado!=NULL){
                printf("Nome do arquivo: %s.\nId: %d.\n", buscado->file.nome, buscado->file.id);
            }else{
                printf("Arquivo com id %d não encontrado.\n", id);
            }
            break;
        case 4:
        //impressão.
            imprime(raiz);
            break;
        default:
            printf("Opção inválida.\n");
            break;
        }
    }
    return 0;
}

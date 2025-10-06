#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

//Declaração das struct usadas pelo sistema.-----
typedef struct horario{ //struct para armazenar horários de filmes.
    int hora;
    int min;
}horario;

typedef struct ingresso //struct para armazenar informações de ingressos.
{
    char filme[20];
    float preco;
    int sala;
    horario hor;
}ingresso;

typedef struct cliente{ //struct para armazenar informações dos clientes.
    char nome[20];
}cliente;


typedef struct pilha //pilha de ingressos.
{
    int topo;
    ingresso pilhaIn[MAX_SIZE];
}pilha;

typedef struct fila //fila de clientes.
{
    int inicio;
    int fim;
    int qtd;
    cliente fil[MAX_SIZE];
}fila;
//-----------------------------------------------

//funções da pilha.------------------------------
int cheiaPilha(pilha *pilha){
    return (pilha->topo==(MAX_SIZE-1));
}

int vaziaPilha(pilha *pilha){
    return (pilha->topo==-1);
}

void initPilha(pilha *pilha, ingresso ing){
    //inicializa a pilha como cheia.
    pilha->topo=(MAX_SIZE - 1);
    //estabelece para qual seção serão esses ingressos.
    for(int i=0; i<=pilha->topo; i++){
        pilha->pilhaIn[i]=ing;
    }
}

ingresso pop(pilha *pilha){ //remove ingresso de uma das pilhas.
    ingresso ing;
    if(vaziaPilha(pilha)){
        printf("Erro. Pilha vazia.\n");
    }else{
        ing = pilha->pilhaIn[pilha->topo];
        pilha->topo--;
        printf("Ingresso removido.\n");
    }
    return ing;
}

void push(pilha *pilha, ingresso ing){ //adiciona igresso a uma das pilhas.
    if(cheiaPilha(pilha)){
        printf("Erro. Pilha cheia.\n");
    }else{
        pilha->topo++;
        pilha->pilhaIn[pilha->topo]=ing;
    }
}

void mostraPilha(pilha *pilha){
    int qtd = pilha->topo + 1;
    printf("Filme: %s.\n secao: %02d:%02d.\n sala: %d.\npreco: %f.\n quantidade restante: %d.\n", pilha->pilhaIn[pilha->topo].filme, 
        pilha->pilhaIn[pilha->topo].hor.hora, pilha->pilhaIn[pilha->topo].hor.min, 
        pilha->pilhaIn[pilha->topo].sala, 
        pilha->pilhaIn[pilha->topo].preco, qtd);
}
//-----------------------------------------------

//funções da fila.-------------------------------
void initFila(fila *fila){ // inicializa a pilha como vazia.
    fila->fim=-1;
    fila->inicio=0;
    fila->qtd=0;
}

int cheiaFila(fila *fila){ // confere se a fila está ceia
    return (fila->qtd==MAX_SIZE);
}

int vaziaFila(fila *fila){ // confere se a fila está vazia
    return (fila->qtd==0);
}

void enfilera(fila *fila, cliente *cli){ // adiciona elemento a fila
    if(cheiaFila(fila)){
        printf("Erro. Fila cheia.");
    }else{
        fila->fim++;
        fila->fil[fila->fim]=(*cli);
        fila->qtd++;

        if(fila->fim==(MAX_SIZE -1)){
            fila->fim=0;
        }
    }
}

void desenfiila(fila *fila){ // remove elemento da fila
    if(vaziaFila(fila)){
        printf("Erro. Fila vazia.");
    }else{
        fila->qtd--;
        fila->inicio++;

        if(fila->inicio==(MAX_SIZE-1)){
            fila->inicio=0;
        }
    }
}

void mostraFila(fila *fila){ // mostra elementos da fila
    int i = fila->inicio;
    int cont = 0;
    while(cont < fila->qtd){
        printf("Cliente esperando na fila: %s\n", fila->fil[i].nome);
        i = (i + 1) % MAX_SIZE;
        cont++;
    }
}
//-----------------------------------------------

//Operações do sistema.--------------------------
void cadClie(cliente *cli, fila *fila){ //registra um cliente na fila.
    printf("Insira o nome do cliente:");
    scanf("%19s", &cli->nome);
    enfilera(fila, cli);
}

void vendeIng(pilha *pilha1, pilha *pilha2, pilha *pilha3, fila *fila){ // remove um ingresso de uma pilha e um cliente da fila(operação de venda)
    int op;
    ingresso ing;
    printf("Selecione um filme em cartaz:\n[1].%s\n[2].%s\n[3].%s\n", pilha1->pilhaIn[pilha1->topo].filme, pilha2->pilhaIn[pilha2->topo].filme, pilha3->pilhaIn[pilha3->topo].filme);
    scanf("%d", &op);
    switch (op)
    {
    case 1:
        ing=pop(pilha1);
        break;
    case 2:
        ing=pop(pilha2);
        break;
    case 3:
        ing=pop(pilha3);
        break;
    default:
        printf("opção inválida.\n");
        return;
    }
    printf("Ingresso de %s vendido para %s.\n", ing.filme, fila->fil[fila->inicio].nome);
    desenfiila(fila);
}

void addIngg(pilha *pilha1, pilha *pilha2, pilha *pilha3, ingresso filme1, ingresso filme2,ingresso filme3){ // adiciona um ingresso a uma das pilahs
    int op; 
    printf("Selecione a seção desejada:");
    scanf("%d", &op);
    switch (op)
    {
    case 1:
        push(pilha1, filme1);
        break;
    case 2:
        push(pilha2, filme2);
        break;
    case 3:
    push(pilha3, filme3);
        break;
    default:
        printf("opção inválida.\n");
        return;
    }
}

void infoPilhas(pilha *pilha1, pilha *pilha2, pilha *pilha3){ // mostra informações de todas as pilhas.
    mostraPilha(pilha1);
    mostraPilha(pilha2);
    mostraPilha(pilha3);
}
//-----------------------------------------------

int main(){
    //inicializa horários das seções.
    horario sec1, sec2, sec3;
    sec1.hora = 15;
    sec1.min = 30;
    sec2.hora = 16;
    sec2.min = 45;
    sec3.hora = 17;
    sec3.min = 15;

    //inicializa seções disponíveis.
    ingresso filme1, filme2, filme3;
    filme1.hor=sec1;
    strcpy(filme1.filme, "O Retorno do Rei");
    filme1.preco=17.50;
    filme1.sala=1;

    filme2.hor=sec2;
    strcpy(filme2.filme, "Uma Nova Esperanca");
    filme2.preco=20.00;
    filme2.sala=2;

    filme3.hor=sec3;
    strcpy(filme3.filme, "Blade Runner");
    filme3.preco=15.25;
    filme3.sala=3;

    //declaração das variáveis que serão usadas pelos sistema.
    cliente cli;
    pilha pilha1, pilha2, pilha3;
    fila fila;

    initPilha(&pilha1, filme1);
    initPilha(&pilha2, filme2);
    initPilha(&pilha3, filme3);
    initFila(&fila);

    int op;
    while(1){
        printf("Selecione uma opção.\n[1].Adicionar cliente na fila\n[2].Vender ingresso.\n[3].Adicionar ingresso a pilha.\n[4].Mostrar pilhas de ingressos.\n[5].Mostrar fila de clientes.\n[0].sair.\n");
        scanf("%d", &op);
        switch (op)
        {
        case 0:
            return 0;
            break;
        case 1:
            cadClie(&cli, &fila);
            break;
        case 2:
            vendeIng(&pilha1, &pilha2, &pilha3, &fila);
            break;
        case 3:
            addIngg(&pilha1, &pilha2, &pilha3, filme1, filme2, filme3);
            break;
        case 4: 
            infoPilhas(&pilha1, &pilha2, &pilha3);
            break;
        case 5:
            mostraFila(&fila);
            break;
        default:
            printf("opção inválida.\n");
            break;
        }
    }
    return 0;
}
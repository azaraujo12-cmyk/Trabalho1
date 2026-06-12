#ifndef LISTA_H
#define LISTA_H

#define MAX 100
/*
   TAD: Tarefa
   Representa uma tarefa na lista de afazeres */
typedef struct {
    int id;
    char descricao[100];
    int concluida; /* 0 = pendente, 1 = concluida */
} Tarefa;
/* TAD: ItemSupermercado
   Representa um produto na lista de compras */
typedef struct {
    int id;
    char nome[100];
    int quantidade;
    float preco;
} ItemSupermercado;

/*
   TAD: Contato
   Representa uma pessoa na agenda de contato */
typedef struct {
    int id;
    char nome[100];
    char telefone[20];
    char email[100];
} Contato;
/*TAD: ListaTarefas
   Lista estática de tarefa */
typedef struct {
    Tarefa itens[MAX];
    int tamanho;
} ListaTarefas;

/*
   TAD: ListaSupermercado
   Lista estática de itens de supermercado */
typedef struct {
    ItemSupermercado itens[MAX];
    int tamanho;
} ListaSupermercado;

/*
   TAD: ListaContatos
   Lista estática de contatos */
typedef struct {
    Contato itens[MAX];
    int tamanho;
} ListaContatos;

/*Protótipos - Lista de Tarefas */
void inicializarTarefas(ListaTarefas *lista);
int listaVaziaTarefas(ListaTarefas *lista);
int listaCheiaTarefas(ListaTarefas *lista);
int inserirTarefaInicio(ListaTarefas *lista, Tarefa t);
int inserirTarefaFim(ListaTarefas *lista, Tarefa t);
int inserirTarefaPosicao(ListaTarefas *lista, Tarefa t, int posicao);
int removerTarefa(ListaTarefas *lista, int id);
int buscarTarefa(ListaTarefas *lista, int id);
void listarTarefas(ListaTarefas *lista);
void marcarConcluida(ListaTarefas *lista, int id);

/* Protótipos - Lista de Supermercado*/
void inicializarSupermercado(ListaSupermercado *lista);
int listaVaziaSupermercado(ListaSupermercado *lista);
int listaCheiaSupermerrcado(ListaSupermercado *lista);
int inserirItemInicio(ListaSupermercado *lista, ItemSupermercado item);
int inserirItemFim(ListaSupermercado *lista, ItemSupermercado item);
int inserirItemPosicao(ListaSupermercado *lista, ItemSupermercado item, int posicao);
int removerItem(ListaSupermercado *lista, int id);
int buscarItem(ListaSupermercado *lista, int id);
void listarSupermercado(ListaSupermercado *lista);

/*Protótipos - Lista de Contatos */
void inicializarContatos(ListaContatos *lista);
int listaVaziaContatos(ListaContatos *lista);
int listaCheiaContatos(ListaContatos *lista);
int inserirContatoInicio(ListaContatos *lista, Contato c);
int inserirContatoFim(ListaContatos *lista, Contato c);
int inserirContatoPosicao(ListaContatos *lista, Contato c, int posicao);
int removerContato(ListaContatos *lista, int id);
int buscarContato(ListaContatos *lista, int id);
void listarContatos(ListaContatos *lista);

#endif

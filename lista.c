#include <stdio.h>
#include <string.h>
#include "lista.h"

/*
   IMPLEMENTAÇÃO - LISTA DE TAREFAS */

/* Inicializa a lista de tarefas com tamanho 0 */
void inicializarTarefas(ListaTarefas *lista) {
    lista->tamanho = 0;
}

/* Retorna 1 se a lista estiver vazia, 0 caso contrário */
int listaVaziaTarefas(ListaTarefas *lista) {
    return lista->tamanho == 0;
}

/* Retorna 1 se a lista estiver cheia, 0 caso contrário */
int listaCheiaTarefas(ListaTarefas *lista) {
    return lista->tamanho == MAX;
}

/* Insere uma tarefa no início da lista
   Desloca todos os elementos uma posição para frente
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirTarefaInicio(ListaTarefas *lista, Tarefa t) {
    if (listaCheiaTarefas(lista)) {
        printf("Erro: lista de tarefas cheia!\n");
        return 0;
    }
    /* Desloca todos os elementos uma posição para frente */
    for (int i = lista->tamanho; i > 0; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[0] = t;
    lista->tamanho++;
    return 1;
}

/* Insere uma tarefa no fim da lista
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirTarefaFim(ListaTarefas *lista, Tarefa t) {
    if (listaCheiaTarefas(lista)) {
        printf("Erro: lista de tarefas cheia!\n");
        return 0;
    }
    lista->itens[lista->tamanho] = t;
    lista->tamanho++;
    return 1;
}

/* Insere uma tarefa em uma posição específica (0-indexado)
   Retorna 1 se sucesso, 0 se posição inválida ou lista cheia */
int inserirTarefaPosicao(ListaTarefas *lista, Tarefa t, int posicao) {
    if (listaCheiaTarefas(lista)) {
        printf("Erro: lista de tarefas cheia!\n");
        return 0;
    }
    if (posicao < 0 || posicao > lista->tamanho) {
        printf("Erro: posicao invalida!\n");
        return 0;
    }
    /* Desloca elementos a partir da posição indicada */
    for (int i = lista->tamanho; i > posicao; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[posicao] = t;
    lista->tamanho++;
    return 1;
}

/* Remove uma tarefa pelo ID
   Retorna 1 se encontrou e removeu, 0 se não encontrou */
int removerTarefa(ListaTarefas *lista, int id) {
    int pos = buscarTarefa(lista, id);
    if (pos == -1) {
        printf("Tarefa com ID %d nao encontrada!\n", id);
        return 0;
    }
    /* Desloca elementos para preencher o espaço */
    for (int i = pos; i < lista->tamanho - 1; i++) {
        lista->itens[i] = lista->itens[i + 1];
    }
    lista->tamanho--;
    printf("Tarefa removida com sucesso!\n");
    return 1;
}

/* Busca uma tarefa pelo ID
   Retorna o índice se encontrar, -1 caso contrário */
int buscarTarefa(ListaTarefas *lista, int id) {
    for (int i = 0; i < lista->tamanho; i++) {
        if (lista->itens[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Lista todas as tarefas na tela */
void listarTarefas(ListaTarefas *lista) {
    if (listaVaziaTarefas(lista)) {
        printf("Nenhuma tarefa cadastrada.\n");
        return;
    }
    printf("\n%-5s %-40s %-10s\n", "ID", "Descricao", "Status");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < lista->tamanho; i++) {
        printf("%-5d %-40s %-10s\n",
               lista->itens[i].id,
               lista->itens[i].descricao,
               lista->itens[i].concluida ? "Concluida" : "Pendente");
    }
    printf("Total: %d tarefa(s)\n", lista->tamanho);
}

/* Marca uma tarefa como concluída pelo ID */
void marcarConcluida(ListaTarefas *lista, int id) {
    int pos = buscarTarefa(lista, id);
    if (pos == -1) {
        printf("Tarefa com ID %d nao encontrada!\n", id);
        return;
    }
    lista->itens[pos].concluida = 1;
    printf("Tarefa marcada como concluida!\n");
}


/*
   IMPLEMENTAÇÃO - LISTA DE SUPERMERCADO*/

/* Inicializa a lista de supermercado com tamanho 0 */
void inicializarSupermercado(ListaSupermercado *lista) {
    lista->tamanho = 0;
}
/* Retorna 1 se a lista estiver vazia */
int listaVaziaSupermercado(ListaSupermercado *lista) {
    return lista->tamanho == 0;
}
/* Retorna 1 se a lista estiver cheia */
int listaCheiaSupermerrcado(ListaSupermercado *lista) {
    return lista->tamanho == MAX;
}

/* Insere item no início da lista de supermercado
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirItemInicio(ListaSupermercado *lista, ItemSupermercado item) {
    if (listaCheiaSupermerrcado(lista)) {
        printf("Erro: lista de supermercado cheia!\n");
        return 0;
    }
    for (int i = lista->tamanho; i > 0; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[0] = item;
    lista->tamanho++;
    return 1;
}

/* Insere item no fim da lista de supermercado
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirItemFim(ListaSupermercado *lista, ItemSupermercado item) {
    if (listaCheiaSupermerrcado(lista)) {
        printf("Erro: lista de supermercado cheia!\n");
        return 0;
    }
    lista->itens[lista->tamanho] = item;
    lista->tamanho++;
    return 1;
}

/* Insere item em uma posição específica
   Retorna 1 se sucesso, 0 se posição inválida ou lista cheia */
int inserirItemPosicao(ListaSupermercado *lista, ItemSupermercado item, int posicao) {
    if (listaCheiaSupermerrcado(lista)) {
        printf("Erro: lista de supermercado cheia!\n");
        return 0;
    }
    if (posicao < 0 || posicao > lista->tamanho) {
        printf("Erro: posicao invalida!\n");
        return 0;
    }
    for (int i = lista->tamanho; i > posicao; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[posicao] = item;
    lista->tamanho++;
    return 1;
}

/* Remove item pelo ID
   Retorna 1 se encontrou e removeu, 0 se não encontrou */
int removerItem(ListaSupermercado *lista, int id) {
    int pos = buscarItem(lista, id);
    if (pos == -1) {
        printf("Item com ID %d nao encontrado!\n", id);
        return 0;
    }
    for (int i = pos; i < lista->tamanho - 1; i++) {
        lista->itens[i] = lista->itens[i + 1];
    }
    lista->tamanho--;
    printf("Item removido com sucesso!\n");
    return 1;
}

/* Busca item pelo ID
   Retorna o índice se encontrar, -1 caso contrário */
int buscarItem(ListaSupermercado *lista, int id) {
    for (int i = 0; i < lista->tamanho; i++) {
        if (lista->itens[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Lista todos os itens do supermercado */
void listarSupermercado(ListaSupermercado *lista) {
    if (listaVaziaSupermercado(lista)) {
        printf("Nenhum item cadastrado.\n");
        return;
    }
    printf("\n%-5s %-30s %-10s %-10s\n", "ID", "Nome", "Qtd", "Preco");
    printf("--------------------------------------------------------------\n");
    float total = 0;
    for (int i = 0; i < lista->tamanho; i++) {
        printf("%-5d %-30s %-10d R$%-8.2f\n",
               lista->itens[i].id,
               lista->itens[i].nome,
               lista->itens[i].quantidade,
               lista->itens[i].preco);
        total += lista->itens[i].quantidade * lista->itens[i].preco;
    }
    printf("--------------------------------------------------------------\n");
    printf("Total estimado: R$%.2f | Itens: %d\n", total, lista->tamanho);
}


/*
   IMPLEMENTAÇÃO - LISTA DE CONTATO */

/* Inicializa a lista de contatos com tamanho 0 */
void inicializarContatos(ListaContatos *lista) {
    lista->tamanho = 0;
}

/* Retorna 1 se a lista estiver vazia */
int listaVaziaContatos(ListaContatos *lista) {
    return lista->tamanho == 0;
}

/* Retorna 1 se a lista estiver cheia */
int listaCheiaContatos(ListaContatos *lista) {
    return lista->tamanho == MAX;
}

/* Insere contato no início da lista
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirContatoInicio(ListaContatos *lista, Contato c) {
    if (listaCheiaContatos(lista)) {
        printf("Erro: lista de contatos cheia!\n");
        return 0;
    }
    for (int i = lista->tamanho; i > 0; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[0] = c;
    lista->tamanho++;
    return 1;
}

/* Insere contato no fim da lista
   Retorna 1 se sucesso, 0 se lista cheia */
int inserirContatoFim(ListaContatos *lista, Contato c) {
    if (listaCheiaContatos(lista)) {
        printf("Erro: lista de contatos cheia!\n");
        return 0;
    }
    lista->itens[lista->tamanho] = c;
    lista->tamanho++;
    return 1;
}

/* Insere contato em posição específica
   Retorna 1 se sucesso, 0 se posição inválida ou lista cheia */
int inserirContatoPosicao(ListaContatos *lista, Contato c, int posicao) {
    if (listaCheiaContatos(lista)) {
        printf("Erro: lista de contatos cheia!\n");
        return 0;
    }
    if (posicao < 0 || posicao > lista->tamanho) {
        printf("Erro: posicao invalida!\n");
        return 0;
    }
    for (int i = lista->tamanho; i > posicao; i--) {
        lista->itens[i] = lista->itens[i - 1];
    }
    lista->itens[posicao] = c;
    lista->tamanho++;
    return 1;
}

/* Remove contato pelo ID
   Retorna 1 se encontrou e removeu, 0 se não encontrou */
int removerContato(ListaContatos *lista, int id) {
    int pos = buscarContato(lista, id);
    if (pos == -1) {
        printf("Contato com ID %d nao encontrado!\n", id);
        return 0;
    }
    for (int i = pos; i < lista->tamanho - 1; i++) {
        lista->itens[i] = lista->itens[i + 1];
    }
    lista->tamanho--;
    printf("Contato removido com sucesso!\n");
    return 1;
}

/* Busca contato pelo ID
   Retorna o índice se encontrar, -1 caso contrário */
int buscarContato(ListaContatos *lista, int id) {
    for (int i = 0; i < lista->tamanho; i++) {
        if (lista->itens[i].id == id) {
            return i;
        }
    }
    return -1;
}
/* Lista todos os contatos */
void listarContatos(ListaContatos *lista) {
    if (listaVaziaContatos(lista)) {
        printf("Nenhum contato cadastrado.\n");
        return;
    }
    printf("\n%-5s %-25s %-15s %-30s\n", "ID", "Nome", "Telefone", "Email");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < lista->tamanho; i++) {
        printf("%-5d %-25s %-15s %-30s\n",
               lista->itens[i].id,
               lista->itens[i].nome,
               lista->itens[i].telefone,
               lista->itens[i].email);
    }
    printf("Total: %d contato(s)\n", lista->tamanho);
}

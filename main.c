#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "lista.h"

/* Variáveis globais para controle de IDs únicos */
int proximoIdTarefa = 1;
int proximoIdItem = 1;
int proximoIdContato = 1;

/*
   Funções auxiliares */

/* Limpa o buffer do teclado após leituras com scanf */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Pausa o terminal e aguarda o usuário pressionar Enter */
void pausar() {
    printf("\nPressione Enter para continuar...");
    limparBuffer();
    getchar();
}

/* Limpa a tela  */
void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/*
   Menus - Tarefas*/

void menuInserirTarefa(ListaTarefas *lista) {
    Tarefa t;
    int opcao, posicao;

    t.id = proximoIdTarefa;
    t.concluida = 0;

    printf("\nDescricao da tarefa: ");
    limparBuffer();
    fgets(t.descricao, sizeof(t.descricao), stdin);
    /* Remove o '\n' que fgets inclui */
    t.descricao[strcspn(t.descricao, "\n")] = '\0';

    printf("\nOnde inserir?\n");
    printf("1. Inicio\n");
    printf("2. Fim\n");
    printf("3. Posicao especifica\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    int ok = 0;
    switch (opcao) {
        case 1:
            ok = inserirTarefaInicio(lista, t);
            break;
        case 2:
            ok = inserirTarefaFim(lista, t);
            break;
        case 3:
            printf("Posicao (0 a %d): ", lista->tamanho);
            scanf("%d", &posicao);
            ok = inserirTarefaPosicao(lista, t, posicao);
            break;
        default:
            printf("Opcao invalida!\n");
            return;
    }

    if (ok) {
        printf("Tarefa inserida com sucesso! ID: %d\n", proximoIdTarefa);
        proximoIdTarefa++;
    }
}

void menuTarefas(ListaTarefas *lista) {
    int opcao, id;

    do {
        limparTela();
        printf("========================================\n");
        printf("         LISTA DE TAREFAS\n");
        printf("========================================\n");
        printf("1. Adicionar tarefa\n");
        printf("2. Remover tarefa\n");
        printf("3. Buscar tarefa por ID\n");
        printf("4. Marcar tarefa como concluida\n");
        printf("5. Listar todas as tarefas\n");
        printf("0. Voltar\n");
        printf("========================================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menuInserirTarefa(lista);
                pausar();
                break;
            case 2:
                printf("ID da tarefa a remover: ");
                scanf("%d", &id);
                removerTarefa(lista, id);
                pausar();
                break;
            case 3:
                printf("ID da tarefa a buscar: ");
                scanf("%d", &id);
                int pos = buscarTarefa(lista, id);
                if (pos == -1) {
                    printf("Tarefa nao encontrada!\n");
                } else {
                    printf("\nTarefa encontrada:\n");
                    printf("ID: %d\n", lista->itens[pos].id);
                    printf("Descricao: %s\n", lista->itens[pos].descricao);
                    printf("Status: %s\n", lista->itens[pos].concluida ? "Concluida" : "Pendente");
                }
                pausar();
                break;
            case 4:
                printf("ID da tarefa a marcar como concluida: ");
                scanf("%d", &id);
                marcarConcluida(lista, id);
                pausar();
                break;
            case 5:
                listarTarefas(lista);
                pausar();
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

/*
   Menus - Supermercado */

void menuInserirItem(ListaSupermercado *lista) {
    ItemSupermercado item;
    int opcao, posicao;

    item.id = proximoIdItem;

    limparBuffer();
    printf("\nNome do produto: ");
    fgets(item.nome, sizeof(item.nome), stdin);
    item.nome[strcspn(item.nome, "\n")] = '\0';

    printf("Quantidade: ");
    scanf("%d", &item.quantidade);

    printf("Preco unitario: R$");
    scanf("%f", &item.preco);

    printf("\nOnde inserir?\n");
    printf("1. Inicio\n");
    printf("2. Fim\n");
    printf("3. Posicao especifica\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    int ok = 0;
    switch (opcao) {
        case 1:
            ok = inserirItemInicio(lista, item);
            break;
        case 2:
            ok = inserirItemFim(lista, item);
            break;
        case 3:
            printf("Posicao (0 a %d): ", lista->tamanho);
            scanf("%d", &posicao);
            ok = inserirItemPosicao(lista, item, posicao);
            break;
        default:
            printf("Opcao invalida!\n");
            return;
    }

    if (ok) {
        printf("Item inserido com sucesso! ID: %d\n", proximoIdItem);
        proximoIdItem++;
    }
}

void menuSupermercado(ListaSupermercado *lista) {
    int opcao, id;

    do {
        limparTela();
        printf("========================================\n");
        printf("       LISTA DE SUPERMERCADO\n");
        printf("========================================\n");
        printf("1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Buscar item por ID\n");
        printf("4. Listar todos os itens\n");
        printf("0. Voltar\n");
        printf("========================================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menuInserirItem(lista);
                pausar();
                break;
            case 2:
                printf("ID do item a remover: ");
                scanf("%d", &id);
                removerItem(lista, id);
                pausar();
                break;
            case 3:
                printf("ID do item a buscar: ");
                scanf("%d", &id);
                int pos = buscarItem(lista, id);
                if (pos == -1) {
                    printf("Item nao encontrado!\n");
                } else {
                    printf("\nItem encontrado:\n");
                    printf("ID: %d\n", lista->itens[pos].id);
                    printf("Nome: %s\n", lista->itens[pos].nome);
                    printf("Quantidade: %d\n", lista->itens[pos].quantidade);
                    printf("Preco: R$%.2f\n", lista->itens[pos].preco);
                }
                pausar();
                break;
            case 4:
                listarSupermercado(lista);
                pausar();
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

/*
   Menus - Contatos */

void menuInserirContato(ListaContatos *lista) {
    Contato c;
    int opcao, posicao;

    c.id = proximoIdContato;

    limparBuffer();
    printf("\nNome: ");
    fgets(c.nome, sizeof(c.nome), stdin);
    c.nome[strcspn(c.nome, "\n")] = '\0';

    printf("Telefone: ");
    fgets(c.telefone, sizeof(c.telefone), stdin);
    c.telefone[strcspn(c.telefone, "\n")] = '\0';

    printf("Email: ");
    fgets(c.email, sizeof(c.email), stdin);
    c.email[strcspn(c.email, "\n")] = '\0';

    printf("\nOnde inserir?\n");
    printf("1. Inicio\n");
    printf("2. Fim\n");
    printf("3. Posicao especifica\n");
    printf("Opcao: ");
    scanf("%d", &opcao);

    int ok = 0;
    switch (opcao) {
        case 1:
            ok = inserirContatoInicio(lista, c);
            break;
        case 2:
            ok = inserirContatoFim(lista, c);
            break;
        case 3:
            printf("Posicao (0 a %d): ", lista->tamanho);
            scanf("%d", &posicao);
            ok = inserirContatoPosicao(lista, c, posicao);
            break;
        default:
            printf("Opcao invalida!\n");
            return;
    }

    if (ok) {
        printf("Contato inserido com sucesso! ID: %d\n", proximoIdContato);
        proximoIdContato++;
    }
}

void menuContatos(ListaContatos *lista) {
    int opcao, id;

    do {
        limparTela();
        printf("========================================\n");
        printf("         LISTA DE CONTATOS\n");
        printf("========================================\n");
        printf("1. Adicionar contato\n");
        printf("2. Remover contato\n");
        printf("3. Buscar contato por ID\n");
        printf("4. Listar todos os contatos\n");
        printf("0. Voltar\n");
        printf("========================================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menuInserirContato(lista);
                pausar();
                break;
            case 2:
                printf("ID do contato a remover: ");
                scanf("%d", &id);
                removerContato(lista, id);
                pausar();
                break;
            case 3:
                printf("ID do contato a buscar: ");
                scanf("%d", &id);
                int pos = buscarContato(lista, id);
                if (pos == -1) {
                    printf("Contato nao encontrado!\n");
                } else {
                    printf("\nContato encontrado:\n");
                    printf("ID: %d\n", lista->itens[pos].id);
                    printf("Nome: %s\n", lista->itens[pos].nome);
                    printf("Telefone: %s\n", lista->itens[pos].telefone);
                    printf("Email: %s\n", lista->itens[pos].email);
                }
                pausar();
                break;
            case 4:
                listarContatos(lista);
                pausar();
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);
}

/*
   Menu Principal*/

int main() {
    ListaTarefas tarefas;
    ListaSupermercado supermercado;
    ListaContatos contatos;

    /* Inicializa todas as listas */
    inicializarTarefas(&tarefas);
    inicializarSupermercado(&supermercado);
    inicializarContatos(&contatos);

    int opcao;

    do {
        limparTela();
        printf("========================================\n");
        printf("     ORGANIZADOR PESSOAL \n");
        printf("========================================\n");
        printf("1. Tarefas\n");
        printf("2. Lista de Supermercado\n");
        printf("3. Contatos\n");
        printf("0. Sair\n");
        printf("========================================\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menuTarefas(&tarefas);
                break;
            case 2:
                menuSupermercado(&supermercado);
                break;
            case 3:
                menuContatos(&contatos);
                break;
            case 0:
                printf("\nAte logo!\n");
                break;
            default:
                printf("Opcao invalida!\n");
                pausar();
        }
    } while (opcao != 0);

    return 0;
}

# Trabalho Prático I - Estrutura de Dados I

## Descrição

Programa de organização pessoal com três módulos:
- **Tarefas**: lista de afazeres com controle de status
- **Supermercado**: lista de compras com quantidade e preço
- **Contatos**: agenda pessoal com nome, telefone e e-mail

Implementado com listas lineares simples **estáticas** (array).

## Estrutura dos Arquivos

```
trabalho1/
├── lista.h     → TAD e protótipos das funções |
├── lista.c     → Implementação das operações
├── main.c      → Menu principal e interface com o usuário
└── README.md   → Este arquivo
```

## Como Compilar

### Manualmente
```bash
gcc lista.c main.c -o programa
```
## Como Executar

```bash
./programa
```

## Operações Disponíveis

Todas as listas suportam as seguintes operações:

| Operação | Descrição |
|---|---|
| Inserir no início | Adiciona elemento na primeira posição |
| Inserir no fim | Adiciona elemento na última posição |
| Inserir em posição | Adiciona em posição escolhida pelo usuário |
| Remover | Remove pelo ID |
| Buscar | Localiza pelo ID |
| Listar | Exibe todos os elementos |

A lista de tarefas também permite marcar itens como concluídos.

## Capacidade Máxima

Cada lista suporta até **100 elementos** (definido pela constante `MAX` em `lista.h`).

## Aluno:

Joelson Araujo da Silva 

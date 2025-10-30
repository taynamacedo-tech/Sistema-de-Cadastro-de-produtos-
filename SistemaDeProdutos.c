/*
   Empresa: Renalf Mega Data
   Sistema: Gerenciamento de Barras Olímpicas
   Estrutura: Lista Simplesmente Encadeada
   Operações: Inclusão, Consulta, Alteração, Remoção e Listagem
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

/*
    Estrutura de um Nó 
*/
// Cada nó representa um produto
struct sNodo {
    int codigo;                    // Código identificador do produto
    char nome[50];                 // Nome do produto
    float preco;                   // Preço do produto
    struct sNodo *prox;            // Ponteiro para o próximo nó da lista
};

typedef struct sNodo Nodo;

/*
    Protótipos das Funções
*/
Nodo* inserirProduto(Nodo *inicio);
void listarProdutos(Nodo *inicio);
void consultarProduto(Nodo *inicio);
Nodo* alterarProduto(Nodo *inicio);
Nodo* removerProduto(Nodo *inicio);
void limparLista(Nodo *inicio);

/*
    Função principal
*/
int main() {
    setlocale(LC_ALL, "Portuguese");
    system("color B");

    Nodo *inicio = NULL;  // Ponteiro inicial da lista (vazia)
    int opcao;

    do {
        printf("\n----- RENALF MEGA DATA -----\n");
        printf(" 1 - Incluir produto\n");
        printf(" 2 - Consultar produto\n");
        printf(" 3 - Alterar produto\n");
        printf(" 4 - Remover produto\n");
        printf(" 5 - Listar produtos\n");
        printf(" 0 - Sair\n");
        printf("------------------------------\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // limpa o buffer

        switch (opcao) {
            case 1:
                inicio = inserirProduto(inicio);
                break;
            case 2:
                consultarProduto(inicio);
                break;
            case 3:
                inicio = alterarProduto(inicio);
                break;
            case 4:
                inicio = removerProduto(inicio);
                break;
            case 5:
                listarProdutos(inicio);
                break;
            case 0:
                printf("\nEncerrando o programa...\n");
                limparLista(inicio);
                break;
            default:
                printf("\nOpção inválida!\n");
        }
    } while (opcao != 0);

    return 0;
}

/*
    Inserção de Produto na Lista (no final)
*/
Nodo* inserirProduto(Nodo *inicio) {
    Nodo *novo = (Nodo*) malloc(sizeof(Nodo));
    if (!novo) {
        printf("Erro de alocação de memória!\n");
        return inicio;
    }

    printf("\n--- Inclusão de Produto ---\n");
    printf("Digite o código do produto: ");
    scanf("%d", &novo->codigo);
    getchar();
    printf("Digite o nome do produto: ");
    fgets(novo->nome, 50, stdin);
    novo->nome[strcspn(novo->nome, "\n")] = '\0';  // remove \n
    printf("Digite o preço: R$ ");
    scanf("%f", &novo->preco);
    getchar();

    novo->prox = NULL;

    // Se a lista estiver vazia
    if (inicio == NULL) {
        inicio = novo;
    } else {
        Nodo *aux = inicio;
        while (aux->prox != NULL)
            aux = aux->prox;
        aux->prox = novo;
    }

    printf("\nProduto incluído com sucesso!\n");
    return inicio;
}

/*
    Listar todos os produtos
*/
void listarProdutos(Nodo *inicio) {
    if (inicio == NULL) {
        printf("\nNenhum produto cadastrado!\n");
        return;
    }

    printf("\n--- LISTA DE PRODUTOS ---\n");
    Nodo *aux = inicio;
    while (aux != NULL) {
        printf("Código: %d\n", aux->codigo);
        printf("Nome: %s\n", aux->nome);
        printf("Preço: R$ %.2f\n", aux->preco);
        printf("--------------------------\n");
        aux = aux->prox;
    }
}

/*
    Consultar produto pelo código
*/
void consultarProduto(Nodo *inicio) {
    if (inicio == NULL) {
        printf("\nLista vazia!\n");
        return;
    }

    int cod;
    printf("\nDigite o código do produto para consultar: ");
    scanf("%d", &cod);

    Nodo *aux = inicio;
    while (aux != NULL && aux->codigo != cod)
        aux = aux->prox;

    if (aux == NULL) {
        printf("\nProduto não encontrado!\n");
    } else {
        printf("\nProduto encontrado:\n");
        printf("Código: %d\n", aux->codigo);
        printf("Nome: %s\n", aux->nome);
        printf("Preço: R$ %.2f\n", aux->preco);
    }
}

/*
    Alterar produto pelo código
*/
Nodo* alterarProduto(Nodo *inicio) {
    if (inicio == NULL) {
        printf("\nLista vazia!\n");
        return inicio;
    }

    int cod;
    printf("\nDigite o código do produto para alterar: ");
    scanf("%d", &cod);
    getchar();

    Nodo *aux = inicio;
    while (aux != NULL && aux->codigo != cod)
        aux = aux->prox;

    if (aux == NULL) {
        printf("\nProduto não encontrado!\n");
    } else {
        printf("\n--- Alteração de Produto ---\n");
        printf("Digite o novo nome: ");
        fgets(aux->nome, 50, stdin);
        aux->nome[strcspn(aux->nome, "\n")] = '\0';
        printf("Digite o novo preço: R$ ");
        scanf("%f", &aux->preco);
        printf("\nProduto alterado com sucesso!\n");
    }

    return inicio;
}

/*
    Remover produto pelo código
*/
Nodo* removerProduto(Nodo *inicio) {
    if (inicio == NULL) {
        printf("\nLista vazia!\n");
        return inicio;
    }

    int cod;
    printf("\nDigite o código do produto para remover: ");
    scanf("%d", &cod);

    Nodo *aux = inicio;
    Nodo *anterior = NULL;

    while (aux != NULL && aux->codigo != cod) {
        anterior = aux;
        aux = aux->prox;
    }

    if (aux == NULL) {
        printf("\nProduto não encontrado!\n");
        return inicio;
    }

    if (anterior == NULL) {
        // Remove o primeiro nó
        inicio = aux->prox;
    } else {
        // Remove nó do meio ou fim
        anterior->prox = aux->prox;
    }

    free(aux);
    printf("\nProduto removido com sucesso!\n");
    return inicio;
}

/*
    Liberar toda a lista da memória
*/
void limparLista(Nodo *inicio) {
    Nodo *aux;
    while (inicio != NULL) {
        aux = inicio;
        inicio = inicio->prox;
        free(aux);
    }
}


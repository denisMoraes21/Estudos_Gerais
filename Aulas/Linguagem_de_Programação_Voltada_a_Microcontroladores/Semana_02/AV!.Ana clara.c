#include <stdio.h>

#define TOTAL_FALHAS 5

int main(void) {
    // Requisito: Vetores de inteiros e strings
    int codigos[TOTAL_FALHAS] = {101, 102, 201, 301, 404};
    char descricoes[TOTAL_FALHAS][100] = {
        "Superaquecimento do motor",
        "Pressao de oleo baixa",
        "Falha de sensoriamento de temperatura",
        "Tensao eletrica fora do limite",
        "Erro desconhecido / Codigo nao especificado"
    };

    int codigoBusca;
    int encontrado = 0;

    // Entrada: Codigo de falha
    printf("Digite o codigo da falha para pesquisa: ");
    if (scanf("%d", &codigoBusca) != 1) {
        printf("Entrada invalida.\n");
        return 1;
    }

    // Requisito: Laco de pesquisa
    for (int i = 0; i < TOTAL_FALHAS; i++) {
        if (codigos[i] == codigoBusca) {
            // Saida: Descricao correspondente
            printf("Descricao: %s\n", descricoes[i]);
            encontrado = 1;
            break;
        }
    }

    // Requisito: Tratar codigo inexistente[cite: 1]
    if (!encontrado) {
        printf("Codigo de falha inexistente.\n");
    }

    return 0;
}
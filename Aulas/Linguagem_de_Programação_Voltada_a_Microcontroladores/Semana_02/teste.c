/* Avaliacao Parcial 01- Logica de Programacao
 * Projeto: Cadastro de Equipamentos
 * Aluno: victor matheus de oliveira sena
 * Turma: Automacao Industrial
 * Data: 05/10/2026
 * Objetivo:
 * Programa para cadastro e listagem de equi
 * pamentos industriais, 
 * validando quantidade e estado de operação. */
#include <stdio.h>   // E/S padrão (printf, scanf, fgets)
#include <string.h>  // Manipulação de strings (strcmp, strcspn) 
#define MAX 5        // Capacidade máxima dos vetores
 njjint main() {
 char nome[MAX][50];    // Matriz de caracteres para nomes
    char setor[MAX][50];   // Matriz de caracteres para setores
    char estado[MAX][20];  // Matriz de caracteres para estados
int quantidade;        // Limite de iterações fornecido pelo utilizador
    int i;                 // Índice de iteração dos laços
printf("=== CADASTRO DE EQUIPAMENTOS ===\n\n");
 printf("Quantos equipamentos deseja cadastrar (maximo 5)? ");
    scanf("%d", &quantidade);
// Validação de limites da quantidade
    if (quantidade <= 0 || quantidade > MAX) {
        printf("Quantidade invalida. Encerrando o programa.\n");
        return 0;                       // Interrupção do fluxo de execução}
getchar(); // Esvaziamento do buffer de entrada (descarte do '\n')
 // Laço de escrita de dados
    for (i = 0; i < quantidade; i++) {
 printf("\nEquipamento %d\n", i + 1);
printf("Nome: ");
        fgets(nome[i], 50, stdin);
        nome[i][strcspn(nome[i], "\n")] = '\0'; // Substituição do '\n' pelo terminador nuloz printf("Setor: ");
        fgets(setor[i], 50, stdin);
        setor[i][strcspn(setor[i], "\n")] = '\0'; // Substituição do '\n' pelo terminador nulo
// Laço de validação com pós-condição
        do {
            printf("Estado (ligado, desligado ou manutencao): ");
            fgets(estado[i], 20, stdin);
            estado[i][strcspn(estado[i], "\n")] = '\0'; // Substituição do '\n' pelo terminador nulo
 // Verificação de conformidade da entrada
            if (strcmp(estado[i], "ligado") != 0 &&
                strcmp(estado[i], "desligado") != 0 &&
                strcmp(estado[i], "manutencao") != 0) {
  printf("Estado invalido! Digite novamente.\n");
            }
// Avaliação do predicado de validação
        } while (strcmp(estado[i], "ligado") != 0 &&
                 strcmp(estado[i], "desligado") != 0 &&
                 strcmp(estado[i], "manutencao") != 0);
    }
// Laço de leitura e apresentação de dados
    printf("\n\n========================================\n");
    printf("       LISTA DE EQUIPAMENTOS\n");
    printf("========================================\n");
for (i = 0; i < quantidade; i++) {
        printf("\nEquipamento %d\n", i + 1);
        printf("Nome   : %s\n", nome[i]);
        printf("Setor  : %s\n", setor[i]);
        printf("Estado : %s\n", estado[i]);}
printf("\n========================================\n");
  return 0; // Código de saída com sucesso
}
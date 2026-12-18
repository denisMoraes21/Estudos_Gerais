/*
* Avaliacao Parcial 01 - Logica de Programacao
* Projeto: Painel de sensores Simulados
* Aluno: Erielson da Silva Cavalacante
* Turma: Automacao Industrial
* Data: 06_10/_2026
*
* Objetivo: simular um painel de monitoramento de sensores, permitindo atualizar consultar os  valores e identificar automaticamente
situações de alerta.
*/

#include <stdio.h> // biblioteca usada para entrada e saida de dadaos.

int main(void) { 
    float temperatura = 0; // serve para armazenar números com casas decimais em C.
    float pressao = 0;
    float nivel = 0;
    float luminosidade = 0;
    int opcao;

    do {
        printf("\n===== PAINEL DE SENSORES =====\n"); // serve para exibir informações na tela.
        printf("1 - Atualizar sensores\n");
        printf("2 - Consultar sensores\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) { // serve para escolher entre várias opções com base no valor de uma variável.

            case 1:
                printf("\n--- Atualizacao dos sensores ---\n");

                printf("Digite a temperatura (C): ");
                scanf("%f", &temperatura);

                printf("Digite a pressao (bar): ");
                scanf("%f", &pressao);

                printf("Digite o nivel (%%): ");
                scanf("%f", &nivel);

                printf("Digite a luminosidade (%%): ");
                scanf("%f", &luminosidade);

                printf("\nSensores atualizados!\n");
                break; // serve para interromper e sair de um case ou de um laço.

            case 2:
                printf("\n===== LEITURA DOS SENSORES =====\n");

                printf("Temperatura: %.2f C\n", temperatura);
                printf("Pressao: %.2f bar\n", pressao);
                printf("Nivel: %.2f %%\n", nivel);
                printf("Luminosidade: %.2f %%\n", luminosidade);

                printf("\n===== ALERTAS =====\n");

                if (temperatura > 80) {
                    printf("ALERTA: Temperatura alta!\n");
                } else {
                    printf("Temperatura normal.\n");
                }

                if (pressao > 100) {
                    printf("ALERTA: Pressao alta!\n");
                } else {
                    printf("Pressao normal.\n");
                }

                if (nivel < 20) {
                    printf("ALERTA: Nivel baixo!\n");
                } else {
                    printf("Nivel normal.\n");
                }

                if (luminosidade < 30) {
                    printf("ALERTA: Luminosidade baixa!\n");
                } else {
                    printf("Luminosidade normal.\n");
                }

                break; // serve para interromper e sair de um case ou de um laço.

            case 0:
                printf("\nPrograma encerrado.\n");
                break; // serve para interromper e sair de um case ou de um laço.

            default: // Opção inválida!.
                printf("\nOpcao invalida!\n");
        }

    } while (opcao != 0); // serve para repetir um código enquanto uma condição for verdadeira.

    return 0; // programa terminou normalmente.
}


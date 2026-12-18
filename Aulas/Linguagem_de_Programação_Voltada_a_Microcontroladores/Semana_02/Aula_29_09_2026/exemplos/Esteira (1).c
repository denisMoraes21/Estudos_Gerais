/*
Avaliação 1, linguagem de programação
aluno: Jhonattan RIobueno
Turma: automação industrial
data: 8/10/2026
projeto: controle de esteira

Objetivos:  simular o funcionamento de uma esteira e criar um Menu
*/







#include <stdio.h>
#include <stdbool.h>

int main(void) {

    /* declaracao das variaveis */
    bool material = false;
    bool emergencia = false;
    bool esteira = false;

    int opcao;
    int leitura;

    do {

        /* menu principal */
        printf("\n\n--- CONTROLE DA ESTEIRA ---\n");
        printf("1 - Informar sensor de material\n");
        printf("2 - Informar botao de emergencia\n");
        printf("3 - Ligar esteira\n");
        printf("4 - Parar esteira\n");
        printf("5 - Consultar estado\n");
        printf("0 - Sair\n");
        printf("Digite uma opcao: ");
        scanf("%d", &opcao);

        if (opcao == 1) {

            printf("Ha material no sensor? 1-Sim ou 0-Nao: ");
            scanf("%d", &leitura);

            if (leitura == 1) {
                material = true;
                printf("Material detectado!\n");
            } else {
                material = false;
                esteira = false;
                printf("Material nao detectado. Esteira parada!\n");
            }

        } else if (opcao == 2) {

            printf("A emergencia esta acionada? 1-Sim ou 0-Nao: ");
            scanf("%d", &leitura);

            if (leitura == 1) {
                emergencia = true;
                esteira = false;
                printf("Emergencia acionada. Esteira parada!\n");
            } else {
                emergencia = false;
                printf("Emergencia desativada!\n");
            }

        } else if (opcao == 3) {

            /* liga somente com material e sem emergencia */
            if (material == true && emergencia == false) {
                esteira = true;
                printf("Esteira ligada!\n");
            } else {
                esteira = false;
                printf("Nao foi possivel ligar a esteira!\n");

                if (material == false) {
                    printf("Motivo: material nao detectado.\n");
                }

                if (emergencia == true) {
                    printf("Motivo: emergencia acionada.\n");
                }
            }

        } else if (opcao == 4) {

            esteira = false;
            printf("Esteira parada!\n");

        } else if (opcao == 5) {

            printf("\n--- ESTADO DO SISTEMA ---\n");

            if (material == true) {
                printf("Material: detectado\n");
            } else {
                printf("Material: nao detectado\n");
            }

            if (emergencia == true) {
                printf("Emergencia: acionada\n");
            } else {
                printf("Emergencia: desativada\n");
            }

            if (esteira == true) {
                printf("Esteira: ligada\n");
            } else {
                printf("Esteira: parada\n");
            }

        } else if (opcao == 0) {

            esteira = false;
            printf("Programa encerrado!\n");

        } else {

            printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}

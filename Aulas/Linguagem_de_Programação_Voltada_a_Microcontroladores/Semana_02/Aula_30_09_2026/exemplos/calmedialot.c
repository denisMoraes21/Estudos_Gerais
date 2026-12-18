/*
*Avaliacao Parcial 01 - Logica de Programacao
* Projeto: 19 calcuçladora de media de lotes 
* Aluno: daniel amaral mesquita
* Turma: Automação Industrial
* Data: 06/10/2026
* Objetivo:avaliar um lote de 10 pecas estao dentro de uma faixa de peso aceitavel.
*/
#include <stdio.h>


int main() {
    float peso[10];
    float minimo, maximo;
    float soma = 0.0, media;
    
    int adequadas = 0;

    printf("========================================\n");
    printf("       CALCULADORA DE MEDIA DE LOTE\n");
    printf("========================================\n\n");

    // Define os limites aceitaveis do lote
    printf("Digite o peso minimo aceitavel (kg): ");
    scanf("%f", &minimo);

    printf("Digite o peso maximo aceitavel (kg): ");
    scanf("%f", &maximo);

    // Recebe o peso das 10 pecas
    for (int i = 0; i < 10; i++) {
        printf("Digite o peso da peca %d (kg): ", i + 1);
        scanf("%f", &peso[i]);

        soma += peso[i];

        // Verifica se a peca esta dentro dos limites
        if (peso[i] >= minimo && peso[i] <= maximo) {
            adequadas++;
        }
    }

    // Calcula a media
    media = soma / 10;

    printf("\n========================================\n");
    printf("              RESULTADO\n");
    printf("========================================\n");
    printf("Peso minimo: %.2f kg\n", minimo);
    printf("Peso maximo: %.2f kg\n", maximo);
    printf("Media do lote: %.2f kg\n", media);
    printf("Pecas adequadas: %d de 10\n", adequadas);

    // Classificacao do lote
    if (adequadas == 10) {
        printf("Situacao do lote: APROVADO\n");
    } else {
        printf("Situacao do lote: REPROVADO\n");
    }

    return 0;
}
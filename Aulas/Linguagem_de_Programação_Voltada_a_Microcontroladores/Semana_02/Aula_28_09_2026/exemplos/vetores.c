#include <stdlib.h>


int *avaliar_leituras(int leituras[], int tamanho_do_vetor){
    int soma = 0;
    int minimo = leituras[0];
    int maximo = leituras[0];
    
    for (int i = 0; i < tamanho_do_vetor; i++) {
        printf("Sensor[%d] = %d C\n", i, leituras[i]);
        soma += leituras[i];
        if (leituras[i] < minimo) {
            minimo = leituras[i];
        }
        if (leituras[i] > maximo) {
            maximo = leituras[i];
        }
    }

    int *retornos = malloc(3 * sizeof(int));
    retornos[0] = soma;
    retornos[1] = minimo;
    retornos[2] = maximo;

    printf("Minimo: %d; maximo: %d\n", minimo, maximo);
    return retornos;
}

double media_calc(int soma, int tamanho) {
    double media = (double)soma / tamanho;
    printf("Soma: %d; media: %.1f C\n", soma, media);
    return media;
}

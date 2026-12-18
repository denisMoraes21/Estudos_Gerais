#include <stdio.h>
#include "vetores.h"

int main(void) {
    int leituras[5] = {26, 28, 30, 32, 34};
    int soma = 0;
    int minimo = leituras[0];
    int maximo = leituras[0];
    int alvo = 30;
    int encontrado = -1;
    int tamanho_do_vetor = sizeof(leituras) / sizeof(leituras[0]);

    int *resultados = avaliar_leituras(leituras, tamanho_do_vetor);
    soma = resultados[0];
    minimo = resultados[1];
    maximo = resultados[2];

    double media = media_calc(soma, tamanho_do_vetor);

    /* A busca pode parar; a soma anterior precisava visitar tudo. */
    for (int i = 0; i < 5; i++) {
        if (leituras[i] == alvo) {
            encontrado = i;
            break;
        }
    }
    if (encontrado >= 0) {
        printf("Encontrado no indice %d\n", encontrado);
    } else {
        printf("Valor ausente\n");
    }
    return 0;
}

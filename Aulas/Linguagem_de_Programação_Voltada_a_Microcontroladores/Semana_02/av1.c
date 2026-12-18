#include <stdio.h>
int main(){

    int paradas[6];
    int i;
    int total = 0;
    int maior =0;

    for (i = 0; i < 6; i++) {
        printf("Digite a duracao da parada %d (em minutos):", i + 1);
        scanf("%d", &paradas[i]);

        if(paradas[i] < 0)
        {

        printf("entrada invalida");
        return 1;
        }
        
        total += paradas[i];

        if (paradas[i] > maior){
            maior = paradas[i];
        }

    }

    printf("\n---CLASSICACAO DAS PARADAS---\n");

    printf("\nTempo total parado: %d minutos\n",total);
    printf("Maior parada: %d minutos \n", maior);

    for ( i = 0; i <6; i++){
        if(paradas[i] <= 10){
           printf("paradas %d: %d minutos - CURTA\n", i + 1, paradas[i]);
        }
        else if (paradas[i] <= 20){
            printf("Parada%d %d minutos - MEDIA\n",i + 1, paradas[i]);
        }
        else{
            printf("Parada%d %d minutos - LONGA\n",i + i, paradas[i]);
        
        }
    }
    return 0;
}
/*
 * Avaliacao Parcial 01 - Logica de Programacao
 * Projeto: Mini Supervisorio em Terminal
 * Nome: William Ramos
 * Turma: Automacao Industrial
 * Data: 05/10/2026
 * 
 * Objetivo: Simula um mini supervisorio em terminal, com controle de motor, sensor,
 * controle de alarme e registro de producao em vetor.
 */
#include <stdio.h> // biblioteca para entrada e saida de dados

int main(){
    // declaracao de variaveis
    int opcao; // variavel para armazenar a opcao do usuario
    int Motor = 0;
    int sensor = 50;
    int producao[10] = {0};
    int quantidade = 0;
    int alarme = 0;
    int i; // variavel para percorrer o vetor

    do{
        printf("\n==== MINI SUPERVISORIO ====\n"); // printf: mostra na tela a mensagem
        printf("Motor: %s\n", Motor? "LIGADO" : "DESLIGADO");
        printf("Sensor: %d\n", sensor);
        printf("Producao: %d/10\n", quantidade);
        printf("Alarme: %s\n", alarme? "ATIVADO" : "DESATIVADO");

        printf("\n1 - Ligar Motor\n");
        printf("2 - Desligar Motor\n");
        printf("3 - Simular Sensor\n");
        printf("4 - Produzir\n");
        printf("5 - Ver Producao\n");
        printf("6 - Ver Status\n");
        printf("7 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao); // scanf: le a opcao digitada pelo usuario

        if(opcao == 1){ // if: verifica se a opcao digitada e 1
            if(sensor > 80){
                printf("Nao e possivel ligar o motor, sensor acima de 80\n");
                alarme = 1;
            } else {
                Motor = 1;
                printf("Motor Ligado\n");
            }
        }
        else if(opcao == 2){
            Motor = 0;
            printf("Motor Desligado\n");
        }
        else if(opcao == 3){
            printf("Digite o valor do sensor: ");
            scanf("%d", &sensor);
            if(sensor > 80){
                alarme = 1;
                Motor = 0; // desliga o motor automaticamente se o sensor estiver acima de 80
                printf("Alarme: Valor muito alto - Motor Desligado por seguranca\n");
            } else {
                alarme = 0;
                printf("Sensor dentro do limite\n");
            }
        }
        else if(opcao == 4){
            if(Motor == 0){
                printf("Nao e possivel produzir, motor desligado\n");
            } else if(sensor > 80){
                printf("Nao e possivel produzir, sensor acima de 80\n");
                alarme = 1;
            } else if(quantidade >= 10){
                printf("Capacidade maxima atingida\n");
            } else {
                producao[quantidade] = 1;
                quantidade++;
                printf("Producao realizada com sucesso\n");
            }
        }
        else if(opcao == 5){
            if(quantidade == 0){
                printf("Nenhuma producao realizada\n");
            } else {
                for(i = 0; i < quantidade; i++){
                    printf("Producao %d: %d\n", i+1, producao[i]);
                }
            }
        }
        else if(opcao == 6){
            printf("Status do Sistema\n");
            printf("Motor: %s\n", Motor? "Ligado" : "Desligado");
            printf("Sensor: %d\n", sensor);
            printf("Producao: %d/10\n", quantidade);
            printf("Alarme: %s\n", alarme? "Ativado" : "Desativado");
        }
        else if(opcao == 7){
            printf("Saindo do sistema...\n");
        }
        else{
            printf("Opcao invalida, tente novamente\n");
        }

    }while(opcao!= 7); // do-while: repete o bloco de codigo enquanto a opcao for diferente de 7

    return 0;
}
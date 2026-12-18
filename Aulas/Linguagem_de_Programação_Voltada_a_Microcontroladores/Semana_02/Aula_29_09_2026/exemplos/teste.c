/*AVALIAÇÃO PARCIAL 01 - LÓGICA DE PROGRAMAÇÃO 
PROJETO: CONTROLE DE ILUMINAÇÃO DE GALPÃO
ALUNO: IGSON MORAES DE MOURA
TURMA: AUTOMAÇÃO INDUSTRIAL 
DATA: 06/10/2026

  OBJETIVO: SIMULAR ILUMINAÇÃO AUTOMATICA DE UM GALPÃO
DESCRIÇÃO: LIGUE AS LUZES QUANDO ESTIVER ESCURO E HOUVER PRESENÇA 
REQUISITOS: OPERADORES LOGICOS; CONDICIONAIS; SIMULAÇÃO DE LUMINOSIDADE E PRESENÇA
ENTRADA: LUMINOSIDADE E SENSOR DE PRESENÇA
CONCLUIDO QUANDO: A LOGICA FUNCIONA EM TODAS AS SITUAÇÕES.*/

#include <stdio.h>

int main() {
    // Declaração das variáveis de entrada
    // luminosidade: 0 para ESCURO, 1 para CLARO
    // presenca: 0 para SEM PRESENÇA, 1 para COM PRESENÇA
    int luminosidade;
    int presenca;

    printf("--- SIMULADOR DE ILUMINAÇÃO AUTOMÁTICA DE GALPÃO ---\n\n");

    // Leitura do estado da luminosidade
    printf("Digite o estado da luminosidade (0 = Escuro, 1 = Claro): ");
    scanf("%d", &luminosidade);

    // Leitura do estado do sensor de presença
    printf("Digite o estado do sensor de presenca (0 = Sem presenca, 1 = Com presenca): ");
    scanf("%d", &presenca);

    printf("\n----------------------------------------------------\n");

    // LÓGICA DE FUNCIONAMENTO:
    // A luz só deve ser LIGADA se estiver ESCURO (luminosidade == 0) 
    // E Houver PRESENÇA (presenca == 1).
    // Usamos o operador lógico E (&&) e o operador lógico NÃO (!) para inverter o valor da luminosidade.
    
    if (!luminosidade && presenca) {
        printf("STATUS DAS LUZES: LIGADAS\n");
        printf("Motivo: O galpao esta escuro E ha pessoas no local.\n");
    } else {
        printf("STATUS DAS LUZES: DESLIGADAS\n");
        
        // Explicando a razão do desligamento para validação
        if (luminosidade) {
            printf("Motivo: O ambiente esta claro.\n");
        } else if (!presenca) {
            printf("Motivo: Nao ha presenca detectada no local.\n");
        }
    }

    printf("----------------------------------------------------\n");

    return 0;
}
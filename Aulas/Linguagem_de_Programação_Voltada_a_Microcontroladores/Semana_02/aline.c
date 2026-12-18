/*
 * Aluno: Aline Cruz Carvalho
 * Disciplina: Automação Industrial
 * Atividade: 16 - Diagnóstico de Motor
 *
 * Objetivo:
 * Verificar as condições de segurança antes de ligar um motor.
 *
 * Descrição:
 * O motor somente será autorizado se a temperatura,
 * a proteção e a manutenção estiverem adequadas.
 */

#include <stdio.h>

int main()
{+
    float temperatura; 
    int protecao;
    int manutencao;

    printf("=== DIAGNOSTICO DE MOTOR ===\n\n");

    printf("Digite a temperatura do motor em Celsius: ");
    scanf("%f100", &temperatura);

    printf("A protecao esta adequada? (1 = Sim / 0 = Nao): ");
    scanf("%d", &protecao);

    printf("A manutencao esta em dia? (1 = Sim / 0 = Nao): ");
    scanf("%d", &manutencao);

    /*
     * A temperatura sera considerada adequada
     * entre 20 e 80 graus Celsius.
     */

    if (temperatura >= 20 && temperatura <= 80 &&
        protecao == 1 && manutencao == 1)
    {
        printf("\nMOTOR AUTORIZADO.\n");
        printf("Todas as condicoes de seguranca estao adequadas.\n");
    }
    else
    {
        printf("\nMOTOR BLOQUEADO.\n");
        printf("Motivo(s) do bloqueio:\n");

        if (temperatura < 20 || temperatura > 80)
        {
            printf("- Temperatura inadequada.\n");
        }

        if (protecao != 1)
        {
            printf("- Protecao inadequada.\n");
        }

        if (manutencao != 1)
        {
            printf("- Manutencao nao esta em dia.\n");
        }
    }

    return 0;
}

/*
 * Avaliacao Parcial 01 - Logica de Programacao
 * Projeto: Controle de Estoque de Sensores
 * Aluno: Ninfa  Sousa Ramos
 * Turma: Automacao Industrial
 * Data:02/10/2026
 *
 * Objetivo:
 * Controlar a quantidade de cinco tipos de sensores
 * armazenados no almoxarifado, calcular o total de
 * itens e identificar quais sensores precisam de reposicao.
 */

   #include <stdio.h> //BIBLIOTECA DE DADOS DE ENTRADA E SAIDA

#define QUANTIDADE_SENSORES 5 // Define a quantidade de sensores que serao controlados
#define ESTOQUE_MINIMO 2 // Define a quantidade minima de sensores que devem estar em estoque

int main() 
{
    char sensores[QUANTIDADE_SENSORES][30] = { // Define os nomes dos sensores
        "Temperatura",
        "Proximidade",
        "Pressao",
        "Luminosidade",
        "Umidade"
    };

    int estoque[QUANTIDADE_SENSORES]; // Define a quantidade de sensores em estoque
    int total_itens = 0;
    int quantidade_reposicao = 0;
    int i;

    // Entrada das quantidades disponiveis de cada sensor.

    printf("          CONTROLE DE ESTOQUE DE SENSORES\n"); // printf: Exibe uma mensagem na tela
    

    for (i = 0; i < QUANTIDADE_SENSORES; i++) // for: Estrutura de repeticao que percorre o vetor de sensores
    {
        printf("Digite a quantidade de sensores de %s: ", sensores[i]);
        scanf("%d", &estoque[i]);

        while (estoque[i] < 0) // while: Serve para nao permitir que o usuario digite uma quantidade negativa de sensores
        {
            printf("Quantidade invalida. Digite um valor maior ou igual a zero: ");
            scanf("%d", &estoque[i]); // scanf: Le a quantidade de sensores digitada pelo usuario
        }

        total_itens = total_itens + estoque[i];
    }

    // Exibe o estoque individual de cada tipo de sensor.
    
    printf("          ESTOQUE ATUAL\n");
    
    for (i = 0; i < QUANTIDADE_SENSORES; i++)
    {
        printf("%-20s: %d unidade(s)\n", sensores[i], estoque[i]);
    }

    // Identifica os sensores abaixo do estoque minimo.

    printf("          LISTA DE REPOSICAO\n");
    

    for (i = 0; i < QUANTIDADE_SENSORES; i++)
    {
        if (estoque[i] < ESTOQUE_MINIMO)
        {
            printf("- %s: precisa de reposicao (%d unidade(s) disponivel(is))\n",
        sensores[i], estoque[i]);

            quantidade_reposicao++;
        }
    }

    if (quantidade_reposicao == 0)
    {
        printf("Nenhum sensor precisa de reposicao.\n");
    }

    // Exibe o total de itens armazenados.

    printf("- Total de sensores em estoque: %d unidade(s)\n", total_itens);
    printf("- Estoque minimo por tipo: %d unidade(s)\n", ESTOQUE_MINIMO);
    

    return 0;
}
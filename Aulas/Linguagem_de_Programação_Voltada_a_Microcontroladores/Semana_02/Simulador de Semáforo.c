// Simulador de semáforo ( projeto número 8 )
// aluno: Igor andré de lima 
// curso : Automação  industrial 
//Data : 06/10/2026
      
#include <stdio.h> 
int main() {          // Declaração de variáveis
    int ciclos, i;    // Entrada: Menu para quantidade de ciclos
    
    printf("Digite a quantidade de ciclos do semaforo: ");
    scanf("%d", &ciclos);  // Laço de repetição para controlar os ciclos
    
    for (i = 1; i <= ciclos; i++) { // estrutura de repetição (ou laço) usada para executar um bloco de código várias vezes de forma automatizada.
        printf("\n--- Ciclo %d ---\n", i);  // Etapas do semáforo com mensagens por cor
        printf("Sinal VERDE: Siga em frente!\n"); // Mostrar o valor guardado em variáveis de tipos diferentes (como números inteiros ou decimais).
        printf("Sinal AMARELO: Atencao, reduza a velocidade!\n");
        printf("Sinal VERMELHO: Pare!\n");
    }

        printf("\n Simulacao concluida com sucesso!\n");

return 0;
}    
  // Explicação da Lógica :
  // Menu e Entrada (ciclos): O programa começa solicitando que o usuário digite o número de ciclos desejados. Esse valor é guardado na variável ciclos. Se o usuário digitar 3, por exemplo, o programa sabe que deve repetir a sequência 3 vezes.  
  // O Laço de Repetição (for): A estrutura para (ou for) inicia um contador i em 1 e estabelece a condição i <= ciclos. Enquanto essa condição for verdadeira, o bloco interno será executado. A cada volta completa, o i aumenta em 1 (i++).
  // Mensagens por Cor: Dentro do laço, as três fases do semáforo (verde, amarelo e vermelho) são impressas em ordem com suas respectivas orientações.  
  //Critério de Conclusão: O programa cumpre o requisito de "Concluído quando: Realiza a quantidade correta de ciclos" porque o laço trava e se encerra automaticamente assim que a variável i ultrapassa o valor armazenado em ciclos, impedindo repetições a mais ou a menos.

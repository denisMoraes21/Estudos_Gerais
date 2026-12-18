/**
 * Arquivo: arquivo.c
 * Autor: Denis Moraes Guimarães
 * Descrição: Exemplos de códigos  
 * Versão: 1.0.0
 * Data: 25/09/2025
 */

// Bibliotecas utilizadas nos exemplos
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

int main(void) {

    /* Tamanho dos números inteiros */ 
    unsigned char numero_1 = 250; // 8 bits (2⁸) -> 0 até 255
    printf("8 bits: %hhu\n", numero_1);
    printf("unsigned char tem %zu byte\n", sizeof(numero_1));

    signed char numero__1 = -128; // 8 bits (2⁸) -> -128 até 127
    printf("8 bits: %hhd\n", numero__1);
    printf("signed char tem %zu byte\n", sizeof(numero__1));

    unsigned short int numero_2 = -1;   // 16 bits (2¹⁶) -> 0 até 65.535
    printf("16 bits: %hu\n", numero_2);
    printf("unsigned short int tem %zu bytes\n", sizeof(numero_2));
    
    signed short int numero__2 = 327;   // 16 bits (2¹⁶) -> -32.768 a 32.767
    printf("16 bits: %hd\n", numero__2);
    printf("signed short int tem %zu bytes\n", sizeof(numero__2));

    unsigned int numero_3 = -3; // 32 bits (2³²) -> 0 até 4.294.967.295 
    printf("32 bits: %u\n", numero_3);
    printf("unsigned int tem %zu bytes\n", sizeof(numero_3));

    signed int numero__3 = -3; // 32 bits (2³²)-> -3-2147483648 a 2147483647
    printf("32 bits: %d\n", numero__3); 
    printf("signed int tem %zu bytes\n", sizeof(numero__3));

    unsigned long int numero_4 = -4; // 64 bits (2⁶⁴) -> 0 a 18446744073709551615
    printf("64 bits: %lu\n", numero_4); 
    printf("unsigned long int tem %zu bytes\n", sizeof(numero_4));

    signed long int numero__4 = -4; // 64 bits (2⁶⁴) -> -9223372036854775808 a 9223372036854775807
    printf("64 bits: %ld\n", numero_4); 
    printf("signed long int tem %zu bytes\n", sizeof(numero__4));

    printf("\n\n\n");

    /* Tamanho dos números de ponto flutuante */
    float numero_flutuante_1 = 1.234567890123456f; // f indica literal float
    double numero_flutuante_2 = 1.234567890123456;

    printf("float:  %.15f\n", numero_flutuante_1);
    printf("double: %.15f\n", numero_flutuante_2);

    printf("\n\n\n");
    
    /* Atualização de variável */
    char letra = 'A';
    printf("letra: %c\n", letra);
    letra = 'B';
    printf("letra: %c\n", letra);
    letra = 'C';
    printf("letra: %c\n", letra);
    char segunda_letra = 'D';
    printf("segunda letra: %c\n", segunda_letra);
    letra = segunda_letra;
    printf("primeira letra: %c\n", letra);   

    float numero_float = 3.1;
    numero_1 = numero_float;
    
    /* Operação de Divisão */
    int valor_1 = 8;
    int valor_2 = 8;
    int valor_divisao = valor_1 / valor_2;
    printf("%d\n", valor_divisao);

    /* Resto de divisão */
    int resto = 43 % 3;
    printf("%d\n", resto);

    /* Incrementar e decrementar */
    printf("Valor 1: %d\n", valor_1);
    valor_1 = valor_1 + 1;
    printf("Valor 1 atualizado: %d\n", valor_1);
    valor_1 += 1;
    printf("Valor 1 novamente atualizado: %d\n", valor_1);
    valor_1++;
    printf("Valor 1 novamente atualizado 2026: %d\n", valor_1);

    printf("Valor 2: %d\n", valor_2);
    valor_2 = valor_2 - 1;
    printf("Valor 2 atualizado: %d\n", valor_2);
    valor_2 -= 1;
    printf("Valor 2 novamente atualizado: %d\n", valor_2);
    valor_2--;
    printf("Valor 2 novamente atualizado 2026: %d\n", valor_2);
    
    /* Comparações */
    bool cap_cell_novo = true; 
    bool cap_cell_antigo = false;
    bool resultado = cap_cell_novo || cap_cell_antigo;
    printf("Estado lógico? %d\n", resultado);
    printf("%d\n", !cap_cell_novo);

    /* Obter resposta do usuário */
    printf("Digite um número: ");
    int numero_digitado;
    scanf("%d", &numero_digitado);
    printf("Número digitado foi: %d\n", numero_digitado);
    return 0; 
}
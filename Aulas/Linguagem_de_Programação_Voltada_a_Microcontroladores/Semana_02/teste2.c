#include "stdio.h"

int main(void) {
    int soma = 0;
    for (int i = 1; i <= 4; i++) {
        soma += i;
    }
    printf("Soma: %d\n", soma);
    return 0;
}
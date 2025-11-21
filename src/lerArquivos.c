#include <stdio.h>
#include <stdlib.h>
#include "../include/frequencia.h"

int main() {
    FrequenciaCaracteres* freq = frequencia_criar();
    
    if (freq == NULL) {
        printf("Erro ao criar estrutura de frequências\n");
        return 1;
    }

    if (frequencia_lerArquivo(freq, "animacao.tex")) {
        frequencia_imprimir(freq, "animacao.tex");
    }

    frequencia_destruir(freq);
    return 0;
}


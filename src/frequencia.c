#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/frequencia.h"

struct FrequenciaCaracteres {
    int frequencias[ASCII_SIZE];
};

FrequenciaCaracteres* frequencia_criar() {
    FrequenciaCaracteres* freq = (FrequenciaCaracteres*)malloc(sizeof(FrequenciaCaracteres));
    if (freq != NULL) {
        memset(freq->frequencias, 0, sizeof(freq->frequencias));
    }
    return freq;
}

void frequencia_destruir(FrequenciaCaracteres* freq) {
    free(freq);
}

int frequencia_lerArquivo(FrequenciaCaracteres* freq, const char* nomeArquivo) {
    if (freq == NULL || nomeArquivo == NULL) {
        return 0;
    }

    FILE* arquivo = fopen(nomeArquivo, "r");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0;
    }

    char caractere;
    while ((caractere = fgetc(arquivo)) != EOF) {
        freq->frequencias[(unsigned char)caractere]++;
    }

    fclose(arquivo);
    return 1;
}

const int* frequencia_obter(FrequenciaCaracteres* freq) {
    if (freq == NULL) {
        return NULL;
    }
    return freq->frequencias;
}

void frequencia_imprimir(FrequenciaCaracteres* freq, const char* nomeArquivo) {
    if (freq == NULL) {
        return;
    }

    printf("Frequencias dos caracteres no arquivo %s:\n", nomeArquivo);
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (freq->frequencias[i] > 0) {
            printf("Caractere '%c' (ASCII %d): %d vezes\n", i, i, freq->frequencias[i]);
        }
    }
}

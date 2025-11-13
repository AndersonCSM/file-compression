#ifndef FREQUENCIA_H
#define FREQUENCIA_H

#define ASCII_SIZE 256

typedef struct FrequenciaCaracteres FrequenciaCaracteres;

// Cria e inicializa uma nova estrutura de frequências
FrequenciaCaracteres* frequencia_criar();

// Libera a memória alocada
void frequencia_destruir(FrequenciaCaracteres* freq);

// Lê um arquivo e atualiza as frequências
int frequencia_lerArquivo(FrequenciaCaracteres* freq, const char* nomeArquivo);

// Retorna o array de frequências (somente leitura)
const int* frequencia_obter(FrequenciaCaracteres* freq);

// Imprime as frequências dos caracteres
void frequencia_imprimir(FrequenciaCaracteres* freq, const char* nomeArquivo);

#endif

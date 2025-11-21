#include "./include/auxiliar.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//inicializar estrutura para escrita de bits em buffer.
EscritorBits* escritorbits_criar(unsigned char* buffer, int capacidade) {
    
    return NULL;
}

//acumular bits em byte completo.
void escritorbits_escrever_bit(EscritorBits* escritor, int bit) {
    
}

//escrever sequência de bits do código.
void escritorbits_escrever_codigo(EscritorBits* escritor, const char* codigo) {
    
}

//preenche último byte, retorna bytes escritos.
int escritorbits_finalizar(EscritorBits* escritor) {
    
    return 0;
}
void escritorbits_destruir(EscritorBits* escritor) {
    free(escritor);
}

//inicializar para leitura sequencial de bits.
LeitorBits* leitorbits_criar(const unsigned char* buffer, int tamanho) {
    
    return NULL;
}

//ler próximo bit procurando pelo próximo byte quando necessário.
int leitorbits_ler_bit(LeitorBits* leitor) {
    
    return 0;
}
int leitorbits_eof(LeitorBits* leitor) {
    // TODO: Verifica fim do buffer.
    return 0;
}
void leitorbits_destruir(LeitorBits* leitor) {
    free(leitor);
}

long arquivo_obter_tamanho(const char* nome_arquivo) {
    // TODO: Usa fopen+fseek+ftell+fclose
    return -1;
}
int arquivo_ler_tudo(const char* nome_arquivo, unsigned char* buffer, int maximo) {
    // TODO: Lê arquivo inteiro para RAM.
    return -1;
}
void imprimir_hex(const char* rotulo, const unsigned char* buffer, int tamanho) {
    printf("%s: ", rotulo);
    for (int i = 0; i < tamanho && i < 16; i++) {
        printf("%02X ", buffer[i]);
    }
    if (tamanho > 16) printf("...");
    printf("\n");
}
void imprimir_estatisticas(long original, long compactado) {
    if (original == 0) return;
    double taxa = (1.0 - (double)compactado / original) * 100;
    printf("Original: %ld bytes\n", original);
    printf("Compactado: %ld bytes\n", compactado);
    printf("Taxa de compressão: %.2f%%\n", taxa);
}

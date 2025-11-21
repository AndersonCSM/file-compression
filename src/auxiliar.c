#include "./include/auxiliar.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//inicializar estrutura para escrita de bits em buffer.
EscritorBits* escritorbits_criar(unsigned char* buffer, int capacidade) {
    EscritorBits* escritor = (EscritorBits*)malloc(sizeof(EscritorBits));
    if (escritor != NULL){
        escritor->buffer = buffer;
        escritor->capacidade = capacidade;
        escritor->byte_atual = 0;
        escritor->byte_accum = 0;
        escritor->bits_no_byte = 0;
    }
    return escritor;
    
}

//acumular bits em byte completo.
void escritorbits_escrever_bit(EscritorBits* escritor, int bit) {
    if (escritor->byte_atual >= escritor->capacidade) return; //Verifica se o escritor alcançou a capacidade máxima

    escritor->byte_accum |= (bit & 1) << escritor->bits_no_byte; //Operação or que adiciona o bit menos significativo realizando deslocamento
    escritor->bits_no_byte++; 
    
    if (escritor->bits_no_byte == 8) {
        escritor->buffer[escritor->byte_atual++] = escritor->byte_accum;
        escritor->byte_accum = 0;
        escritor->bits_no_byte = 0;
    } //Quando tem 8 bits, completa o byte, escreve o byte e avança para proxima posição
}

//escrever sequência de bits do código.
void escritorbits_escrever_codigo(EscritorBits* escritor, const char* codigo) {
     for (int i = 0; codigo[i] != '\0'; i++) {
        escritorbits_escrever_bit(escritor, codigo[i] - '0');
    }
}

//preenche último byte, retorna bytes escritos.
int escritorbits_finalizar(EscritorBits* escritor) {
    //verifica se tem bits pendentes e escreve caso necessario
    if (escritor->bits_no_byte > 0) {
        escritor->buffer[escritor->byte_atual++] = escritor->byte_accum;
    }
    int bytes_escritos = escritor->byte_atual;
    escritor->byte_accum = 0;
    escritor->bits_no_byte = 0;
    return bytes_escritos; //Retorna o numero total de bytes escritos
}
void escritorbits_destruir(EscritorBits* escritor) {
    free(escritor);
}

//inicializar para leitura sequencial de bits.
LeitorBits* leitorbits_criar(const unsigned char* buffer, int tamanho) {
    
    //cria o leitor de bits para ser utilizados nas funções posteriores
    LeitorBits* leitor = (LeitorBits*)malloc(sizeof(LeitorBits));
    if (leitor != NULL){
        leitor->buffer = buffer;
        leitor->tamanho = tamanho;
        leitor->byte_atual = 0;
        leitor->byte_atual_val = 0;
        leitor->bits_no_byte = 0;
    }
    
    return leitor;
}


//ler próximo bit procurando pelo próximo byte quando necessário.
int leitorbits_ler_bit(LeitorBits* leitor) {
    if (leitorbits_eof(leitor)) return -1;
    
    if (leitor->bits_no_byte == 0) {
        leitor->byte_atual_val = leitor->buffer[leitor->byte_atual++];
        leitor->bits_no_byte = 8;
    }
    
    int bit = (leitor->byte_atual_val >> (8 - leitor->bits_no_byte)) & 1;
    leitor->bits_no_byte--;
    return bit;
}

//Função para verificar se leu todos os bytes do buffer e todos os bits do ultimo byte
int leitorbits_eof(LeitorBits* leitor) {

     return (leitor->byte_atual >= leitor->tamanho) && (leitor->bits_no_byte == 0);
}
void leitorbits_destruir(LeitorBits* leitor) {
    free(leitor);
}

long arquivo_obter_tamanho(const char* nome_arquivo) {
      FILE* arquivo = fopen(nome_arquivo, "rb");  
    
    fseek(arquivo, 0, SEEK_END);  //vai até o final do arquivo
    long tamanho = ftell(arquivo); //obtém posição atual = tamanho
    fclose(arquivo); 
    
    return tamanho;
    
}

//ler todo o arquivo
int arquivo_ler_tudo(const char* nome_arquivo, unsigned char* buffer, int maximo) {
    FILE* arquivo = fopen(nome_arquivo, "rb");
    if (!arquivo) return -1;
    
    int lidos = fread(buffer, 1, maximo, arquivo);
    fclose(arquivo);
    
    return lidos;
    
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

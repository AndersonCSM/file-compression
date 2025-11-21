#ifndef AUXILIAR_H
#define AUXILIAR_H


//Estrutura para escrever os bits em um buffer
typedef struct EscritorBits {
    unsigned char* buffer;
    int capacidade;
    int byte_atual;
    unsigned char byte_accum;
    int bits_no_byte;
} EscritorBits;

//Estutura para ler os bits
typedef struct LeitorBits {
    const unsigned char* buffer;
    int tamanho;
    int byte_atual;
    unsigned char byte_atual_val;
    int bits_no_byte;
} LeitorBits;

EscritorBits* escritorbits_criar(unsigned char* buffer, int capacidade);
void escritorbits_escrever_bit(EscritorBits* escritor, int bit);
void escritorbits_escrever_codigo(EscritorBits* escritor, const char* codigo);
int escritorbits_finalizar(EscritorBits* escritor);
void escritorbits_destruir(EscritorBits* escritor);

LeitorBits* leitorbits_criar(const unsigned char* buffer, int tamanho);
int leitorbits_ler_bit(LeitorBits* leitor);
int leitorbits_eof(LeitorBits* leitor);
void leitorbits_destruir(LeitorBits* leitor);

long arquivo_obter_tamanho(const char* nome_arquivo);
int arquivo_ler_tudo(const char* nome_arquivo, unsigned char* buffer, int maximo);

void imprimir_hex(const char* rotulo, const unsigned char* buffer, int tamanho);
void imprimir_estatisticas(long original, long compactado);

#endif

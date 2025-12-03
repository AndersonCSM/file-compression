#ifndef AUXILIAR_H
#define AUXILIAR_H

#include "arvore_huffman.h"

// Estrutura para escrever os bits em um buffer
/*
Escreve bit a bit ao invés de byte a byte.
Escolhido por permite escrever com tamanhos diferentes 101, 1110
*/
typedef struct EscritorBits
{
  unsigned char *buffer;    // array que os bits serão armazenados
  int capacidade;           // tamanho do buffer
  int byte_atual;           // indice do byte atual no buffer (auxiliar para descobrir a posição)
  unsigned char byte_accum; // Byte sendo montado bit a bit (0-255) XXXX_XXXX
  int bits_no_byte;         // quantidade de bits escritos no byte_accum para saber a quantidade de zeros para preencher
} EscritorBits;

// Estutura para ler os bits
// ler os bits do buffer
typedef struct LeitorBits
{
  const unsigned char *buffer;  // array que os bits serão armazenados
  int tamanho;                  // tamanho do buffer
  int byte_atual;               // indice do byte atual na leitura
  unsigned char byte_atual_val; // valor do byte atual
  int bits_no_byte;             // quantos bits existem dentro do byte lido
} LeitorBits;

EscritorBits *escritorbits_criar(unsigned char *buffer, int capacidade); // inicializa uma estrutura para escrever
void escritorbits_escrever_bit(EscritorBits *escritor, int bit);
void escritorbits_escrever_codigo(EscritorBits *escritor, const char *codigo);
int escritorbits_finalizar(EscritorBits *escritor);
void escritorbits_destruir(EscritorBits *escritor);

LeitorBits *leitorbits_criar(const unsigned char *buffer, int tamanho); // inicializa uma estrutura de leitura
int leitorbits_ler_bit(LeitorBits *leitor);
int leitorbits_eof(LeitorBits *leitor);
void leitorbits_destruir(LeitorBits *leitor);

long arquivo_obter_tamanho(const char *nome_arquivo);
int arquivo_ler_tudo(const char *nome_arquivo, unsigned char *buffer, int maximo);

void imprimir_hex(const char *rotulo, const unsigned char *buffer, int tamanho);
void imprimir_estatisticas(long original, long compactado);
void arvorehuffman_imprimir(Node *raiz);

// --- Frequencia (Migrado de frequencia.h) ---
#define ASCII_SIZE 256

// array de 256 posições, contando qtd de vezes cada caractere aparece no arquivo
typedef struct FrequenciaCaracteres FrequenciaCaracteres;

// Cria e inicializa uma nova estrutura de frequências
FrequenciaCaracteres *frequencia_criar();

// Libera a memória alocada
void frequencia_destruir(FrequenciaCaracteres *freq);

// Lê um arquivo e atualiza as frequências
int frequencia_lerArquivo(FrequenciaCaracteres *freq, const char *nomeArquivo);

// Retorna o array de frequências (somente leitura)
const int *frequencia_obter(FrequenciaCaracteres *freq);

// Imprime as frequências dos caracteres
void frequencia_imprimir(FrequenciaCaracteres *freq, const char *nomeArquivo);

// --- LerBit (Migrado de lerBit.c) ---
typedef struct SimpleBitBuffe
{
  unsigned char buffer; //[0 - 255]
  unsigned bufferSize;  // 8 Escrever
} SimpleBitBuffer;

// callbacks
void initBuffer(SimpleBitBuffer *b);
void writeBuffer(SimpleBitBuffer *b, unsigned char bit);
void limparBuffer(SimpleBitBuffer *b);

#endif

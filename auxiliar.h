#ifndef AUXILIAR_H
#define AUXILIAR_H

#include "arvore_huffman.h"

// Estrutura para escrever os bits em um buffer
typedef struct EscritorBits
{
  unsigned char *buffer;
  int capacidade;
  int byte_atual;
  unsigned char byte_accum;
  int bits_no_byte;
} EscritorBits;

// Estutura para ler os bits
typedef struct LeitorBits
{
  const unsigned char *buffer;
  int tamanho;
  int byte_atual;
  unsigned char byte_atual_val;
  int bits_no_byte;
} LeitorBits;

EscritorBits *escritorbits_criar(unsigned char *buffer, int capacidade);
void escritorbits_escrever_bit(EscritorBits *escritor, int bit);
void escritorbits_escrever_codigo(EscritorBits *escritor, const char *codigo);
int escritorbits_finalizar(EscritorBits *escritor);
void escritorbits_destruir(EscritorBits *escritor);

LeitorBits *leitorbits_criar(const unsigned char *buffer, int tamanho);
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
  unsigned bufferSize;  //==8 Escrever
} SimpleBitBuffer;

// callbacks
void initBuffer(SimpleBitBuffer *b);
void writeBuffer(SimpleBitBuffer *b, unsigned char bit);
void limparBuffer(SimpleBitBuffer *b);

int arvorehuffman_salvar_arquivo(const char *nome_arquivo_arv, Node *raiz);

/**
 * Salva a árvore de Huffman em formato texto (.txt) mostrando a estrutura
 * @param nome_arquivo_txt Caminho do arquivo .txt
 * @param raiz Raiz da árvore
 * @return 1 se sucesso, 0 se erro
 */
int arvorehuffman_salvar_txt(const char *nome_arquivo_txt, Node *raiz);

Node *arvorehuffman_carregar_arquivo(const char *nome_arquivo_arv);

#endif

#ifndef ARVORE_HUFFMAN_H
#define ARVORE_HUFFMAN_H

#include <stdint.h>

/*
 * Estrutura de um nó da árvore de Huffman.
 * Cada nó pode ser folha (símbolo) ou interno (combinação).
 */
typedef struct NoHuffman {
    unsigned char simbolo;            // Byte representado na folha, irrelevante para nó interno
    int frequencia;                   // Frequência deste símbolo (ou soma das filhas)
    struct NoHuffman* esquerda;       // Filho esquerdo
    struct NoHuffman* direita;        // Filho direito
} NoHuffman;

/*
 * Tabela de Códigos Huffman:
 * Associa cada byte ao seu código binário em string (pode substituir por vetor de bits).
 */
typedef struct TabelaHuffman {
    char* codigo[256];          // Ponteiro para string binária de cada byte
    int tamanho[256];           // Tamanho (em bits) de cada código
} TabelaHuffman;

//cria nó folha para um símbolo.
NoHuffman* nohuffman_criar_folha(unsigned char simbolo, int frequencia);
//cria nó interno, combinando dois nós filhos.
NoHuffman* nohuffman_criar_interno(NoHuffman* esquerda, NoHuffman* direita);
//libera memória de uma árvore (pós-ordem).
void arvorehuffman_destruir(NoHuffman* raiz);
//constrói a árvore de Huffman a partir do vetor de frequências.
NoHuffman* arvorehuffman_construir(const int* frequencias);
//gera a tabela de códigos percorrendo a árvore recursivamente.
void arvorehuffman_gerar_tabela(NoHuffman* raiz, TabelaHuffman* tabela);
//função auxiliar recursiva para gerar códigos
void arvorehuffman_gerar_tabela_rec(NoHuffman* no, char* codigo, int profundidade, TabelaHuffman* tabela);
//serializa a árvore em um buffer para o arquivo compactado.
int arvorehuffman_serializar(NoHuffman* raiz, unsigned char* buffer, int tam_buffer);
//desserializa a árvore a partir do buffer lido do arquivo compactado.
NoHuffman* arvorehuffman_desserializar(const unsigned char* buffer, int tam_buffer);
//verifica se um nó é folha.
int nohuffman_eh_folha(NoHuffman* no);
//imprime a árvore (para debug).
void arvorehuffman_imprimir(NoHuffman* raiz);

#endif

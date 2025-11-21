#ifndef ARVORE_HUFFMAN_H
#define ARVORE_HUFFMAN_H

#include <stdint.h>

/*
 * Estrutura de um nó da árvore de Huffman.
 * Cada nó pode ser folha (símbolo) ou interno (combinação).
 */
typedef struct Node {
    unsigned char simbolo;            // Byte representado na folha, irrelevante para nó interno
    unsigned frequencia;                   // Frequência deste símbolo (ou soma das filhas)
    struct Node* esq;       // Filho esquerdo
    struct Node* dir;        // Filho direito
} Node;

/*
 * Tabela de Códigos Huffman:
 * Associa cada byte ao seu código binário em string (pode substituir por vetor de bits).
 */
typedef struct TabelaHuffman {
    unsigned char* codigo[256];          // Ponteiro para string binária de cada byte
    unsigned tamanho[256];           // Tamanho (em bits) de cada código
} TabelaHuffman;

//cria nó folha para um símbolo.
Node* Node_criar_folha(unsigned char simbolo, int frequencia);

//cria nó interno, combinando dois nós filhos.
Node* Node_criar_interno(Node* esq, Node* dir);

//libera memória de uma árvore (pós-ordem).
void arvorehuffman_destruir(Node* raiz);

//constrói a árvore de Huffman a partir do vetor de frequências.
Node* arvorehuffman_construir(const int* frequencias);

//gera a tabela de códigos percorrendo a árvore recursivamente.
void arvorehuffman_gerar_tabela(Node* raiz, TabelaHuffman* tabela);

//função auxiliar recursiva para gerar códigos
void arvorehuffman_gerar_tabela_rec(Node* no, char* codigo, int profundidade, TabelaHuffman* tabela);

//serializa a árvore em um buffer para o arquivo compactado.
int arvorehuffman_serializar(Node* raiz, unsigned char* buffer, int tam_buffer);

//desserializa a árvore a partir do buffer lido do arquivo compactado.
Node* arvorehuffman_desserializar(const unsigned char* buffer, int tam_buffer);

//verifica se um nó é folha.
int Node_eh_folha(Node* no);

//imprime a árvore (para debug).
void arvorehuffman_imprimir(Node* raiz);

#endif

#ifndef ARVORE_HUFFMAN_H
#define ARVORE_HUFFMAN_H

#include <stdint.h>

/*
Estrutura de um nó da árvore de Huffman.
Cada nó pode ser folha ou interno (usado para combinação a partir da frequência).
- simbolo é essencial para nó folha
- simbolo é irrelevante para nó interno, pois é usado apenas para facilitar a soma dos elementos
*/
typedef struct node
{
    unsigned char simbolo; // Byte representado na folha, essencial para o
    unsigned int freq;     // Frequência deste símbolo (ou soma das filhas)
    struct node *esq;      // Filho esquerdo
    struct node *dir;      // Filho direito
} Node;

/*
Tabela de Códigos Huffman
Associa cada byte ao seu código binário em string (pode substituir por vetor de bits).
 */
typedef struct TabelaHuffman
{
    unsigned char *codigo[256]; // Ponteiro para string binária de cada byte
    unsigned tamanho[256];      // Tamanho (em bits) de cada código (precisa saber quantos bits à direita são válidos)
} TabelaHuffman;
/*
Em Compressores profissionais é necessário trocar a abordagem de vetorr de char por código int:
typedef struct TabelaHuffman {
    unsigned int codigo[256];   // 00...00101 (Número 5)
    unsigned tamanho[256];      // 5 (precisa saber quantos bits à direita são válidos)
} TabelaHuffman;
*/

/*
Estrutura do MinHeap (Fila de Prioridade)
Estrutura auxiliar para a construção da árvore
Ela permite extrair o nó de menor frequência eficientemente
- O menor elemento está sempre na raiz (array[0])
- Cada nó pai tem frequência menor que seus filhos
*/
typedef struct MinHeap
{
    unsigned tamanho;    // Quantos nós estão na fila agora | Serve para saber onde inserir o próximo elemento (no final)
    unsigned capacidade; // Tamanho máximo do array | Serve para evitar que se escreva fora da memória alocada
    Node **array;        // É um Array de endereços (PONTEIROS) para os nós da árvore | O Heap só guarda uma lista de "endereços" apontando para esses nós
} MinHeap;

// cria nó folha para um símbolo.
Node *Node_criar_folha(unsigned char simbolo, int frequencia);

// cria nó interno, combinando dois nós filhos.
Node *Node_criar_interno(Node *esq, Node *dir);

// libera memória de uma árvore (pós-ordem).
void arvorehuffman_destruir(Node *raiz);

// constrói a árvore de Huffman a partir do vetor de frequências.
Node *arvorehuffman_construir(const int *frequencias);

// gera a tabela de códigos percorrendo a árvore recursivamente.
void arvorehuffman_gerar_tabela(Node *raiz, TabelaHuffman *tabela);

// função auxiliar recursiva para gerar códigos
void arvorehuffman_gerar_tabela_rec(Node *no, char *codigo, int profundidade, TabelaHuffman *tabela);

// serializa a árvore em um buffer para o arquivo compactado.
int arvorehuffman_serializar(Node *raiz, unsigned char *buffer, int tam_buffer);

// desserializa a árvore a partir do buffer lido do arquivo compactado.
Node *arvorehuffman_desserializar(const unsigned char *buffer, int tam_buffer);

// verifica se um nó é folha.
int Node_folha(Node *no);

#endif

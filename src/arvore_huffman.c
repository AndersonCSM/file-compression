#include "./include/arvore_huffman.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//cria um nó folha de Huffman.
Node* Node_criar_folha(unsigned char simbolo, int frequencia) {
    // TODO: Aloca e preenche campos do nó folha.
    return NULL;
}

//cria um nó interno, que aponta para dois filhos.
Node* Node_criar_interno(Node* esq, Node* dir) {
    // TODO: Soma frequências, filhos definidos, símbolo pode ser 0/irrelevante.
    return NULL;
}

//libera memória da árvore toda (pós-ordem!)
void arvorehuffman_destruir(Node* raiz) {
    //Recursão liberando esq, dir, depois "raiz".
}

//construir árvore usando algoritmo de Huffman.
Node* arvorehuffman_construir(const int* frequencias) {
    
    return NULL;
}

// Inicializar tabela e chamar função recursiva.
void arvorehuffman_gerar_tabela(Node* raiz, TabelaHuffman* tabela) {
    
}

//função recursiva para preencher tabela de códigos.
void arvorehuffman_gerar_tabela_rec(Node* no, char* codigo, int prof, TabelaHuffman* tabela) {
    //a cada chamada: adiciona '0' (esq) ou '1' (dir) ao código temporário.
}

//serializa a árvore em buffer binário.
int arvorehuffman_serializar(Node* raiz, unsigned char* buffer, int tam_buffer) {
    //percorre em Pré-ordem, grava tipo de nó recursivamente.
    return 0;
}

//recupera árvore do buffer serializado.
Node* arvorehuffman_desserializar(const unsigned char* buffer, int tam_buffer) {
    //Lê tipo, símbolo, recursão.
    return NULL;
}

int Node_eh_folha(Node* no) {
    //Retorna 1 se folha, 0 se interno.
    return 0;
}

void arvorehuffman_imprimir(Node* raiz) {
    //Recursivo, imprime com indentação.
}

#include "../include/arvore_huffman.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

Node *Node_criar_folha(unsigned char simbolo, int frequencia)
{
    // cria um nó folha de Huffman

    Node *temp = (Node *)malloc(sizeof(Node));

    temp->simbolo = simbolo;
    temp->freq = frequencia;

    temp->esq = temp->dir = NULL;

    return temp;
}

Node *Node_criar_interno(Node *esq, Node *dir)
{
    /*
    Esta função cria um novo nó "pai" (nó interno) na árvore de Huffman.
    Ela recebe dois nós existentes (esq e dir) como filhos e calcula a frequência
    do novo nó somando as frequências dos filhos. O campo simbolo é preenchido com 0,
    pois nós internos não armazenam dados reais, servindo apenas para estruturar o
    caminho na árvore. Retorna um ponteiro para o novo nó criado
    */

    // Aloca memória para o novo nó pai
    Node *pai = (Node *)malloc(sizeof(Node));

    if (pai == NULL)
        return NULL; // Verificação de segurança

    // Soma das frequências
    pai->freq = esq->freq + dir->freq;

    // Filhos definidos
    pai->esq = esq;
    pai->dir = dir;

    // Símbolo para debug (opcional) 0 - sem problemas
    pai->simbolo = 0;

    return pai;
}

int Node_folha(Node *no)
{
    /*
    Verifica se é um nó folha

    Se não tem filhos, é folha. Logo, o 'simbolo' é válido
    */
    return (no->esq == NULL && no->dir == NULL); // retorna 0 ou 1
}

void arvorehuffman_destruir(Node *raiz)
{
    /*
    libera memória da árvore toda (pós-ordem)
    Percurso em pós ordem - liberando esq, dir, depois "raiz".
    */
    if (raiz == NULL)
        return;

    arvorehuffman_destruir(raiz->esq);
    arvorehuffman_destruir(raiz->dir);

    free(raiz);
}

MinHeap *MinHeap_criar(unsigned capacidade)
{
    /*
    Cria e inicializa uma estrutura MinHeap
    */

    MinHeap *minHeap = (MinHeap *)malloc(sizeof(MinHeap));

    minHeap->tamanho = 0;             // define o tamanho inicial como 0
    minHeap->capacidade = capacidade; // por default é repassado a quantiade de 256 elementos (0 - 255)

    minHeap->array = (Node **)malloc(minHeap->capacidade * sizeof(Node *)); // alocando um array de ponteiros

    return minHeap;
}

unsigned MinHeap_tamanho(MinHeap *minHeap)
{
    /*
    Faz um get da quantidade atual de elementos da Heap
    */
    return minHeap->tamanho;
}

void MinHeap_swap(Node **a, Node **b)
{
    /*
    Clássico swap, agora para troca os endereços do array da heap
    */
    Node *t = *a;
    *a = *b;
    *b = t;
}

void MinHeap_heapify(MinHeap *minHeap, int idx)
{
    /*
    Mantém a propriedade de garantir que o nó pai deve ser menor que os filhos
    a propriedade pode ser quebrada durante remoção.
    */
    int menor = idx;

    /*
    Método de controle de índice
    Ex:
    idx = 0 (raiz)
    esq = 2*0 + 1 = 1
    dir = 2*0 + 2 = 2
    */
    int esq = 2 * idx + 1;
    int dir = 2 * idx + 2;

    // identifica qual é o elemento com menor frequência entre pai e filhos
    /*
    verifica se o filho esquerdo existe

    se o índice calculado (esq) for maior ou igual ao tamanho total do heap,
    significa que esse nó não existe (estamos fora do array).
    &&
    depois verifica se a frequencia esquerda é ainda menor, se for, atualizar o indice de menor
    */
    if ((unsigned)esq < minHeap->tamanho && minHeap->array[esq]->freq < minHeap->array[menor]->freq)
        menor = esq;

    // verifica se o filho direito existe e depois verifica  se a frequencia direita é ainda menor
    if ((unsigned)dir < minHeap->tamanho && minHeap->array[dir]->freq < minHeap->array[menor]->freq)
        menor = dir;

    // se o menor for diferente do indice pai, então realize o swap
    if (menor != idx)
    {
        MinHeap_swap(&minHeap->array[menor], &minHeap->array[idx]); // swap de endereços com base nos indices.
        MinHeap_heapify(minHeap, menor);                            // verifica recursivamente se a troca não quebra a propriedade da heap
    }
}

Node *MinHeap_extrairMin(MinHeap *minHeap)
{
    // Remove e retorna o nó com a menor frequência (a raiz do heap [0])

    // valida se a heap existe
    if (minHeap->tamanho <= 0)
        return NULL;

    Node *temp = minHeap->array[0];                           // salva a raiz
    minHeap->array[0] = minHeap->array[minHeap->tamanho - 1]; // atualiza o novo menor
    minHeap->tamanho--;                                       // atualiza tamanho
    MinHeap_heapify(minHeap, 0);                              // valida se não quebrou a lógica da heap

    return temp; // retorno o nó de menor frequencia
}

void MinHeap_inserir(MinHeap *minHeap, Node *no)
{
    if (minHeap->tamanho == minHeap->capacidade)
        return; // Heap cheio

    int i = minHeap->tamanho++;
    minHeap->array[i] = no;

    // Fixa a propriedade do min heap (sobe o elemento se for menor que o pai)
    while (i && minHeap->array[i]->freq < minHeap->array[(i - 1) / 2]->freq)
    {
        MinHeap_swap(&minHeap->array[i], &minHeap->array[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void MinHeap_destruir(MinHeap *minHeap)
{
    // desalocação de memória da heap

    free(minHeap->array); // primeiro o array e depois a estrutura heap
    free(minHeap);
}

// construir árvore usando algoritmo de Huffman.
Node *arvorehuffman_construir(const int *frequencias)
{
    // 1. Cria uma MinHeap (capacidade 256 pois é o máx de bytes distintos)
    MinHeap *heap = MinHeap_criar(256);

    // 2. Cria nós folha para cada byte com frequência > 0 e põe na Heap
    for (int i = 0; i < 256; i++)
    {
        if (frequencias[i] > 0)
        {
            Node *no = Node_criar_folha((unsigned char)i, frequencias[i]);
            MinHeap_inserir(heap, no);
        }
    }

    // 3. Loop principal de Huffman
    while (MinHeap_tamanho(heap) > 1)
    {
        // Pega os dois menores
        Node *esq = MinHeap_extrairMin(heap);
        Node *dir = MinHeap_extrairMin(heap);

        // Cria o pai unindo eles (usando sua função!)
        Node *pai = Node_criar_interno(esq, dir);

        // Devolve o pai para a heap
        MinHeap_inserir(heap, pai);
    }

    // 4. O último nó restante é a raiz da árvore
    Node *raiz = MinHeap_extrairMin(heap);

    // Libera a estrutura da heap (mas não os nós da árvore!)
    MinHeap_destruir(heap);

    return raiz;
}

void arvorehuffman_gerar_tabela_rec(Node *no, char *codigo, int prof, TabelaHuffman *tabela)
{
    // Caso base: nó é folha
    if (Node_folha(no))
    {
        codigo[prof] = '\0'; // Finaliza a string

        // Aloca memória para a string do código e copia
        // +1 para o caractere nulo
        tabela->codigo[no->simbolo] = (unsigned char *)malloc((prof + 1) * sizeof(char));
        strcpy((char *)tabela->codigo[no->simbolo], codigo);

        tabela->tamanho[no->simbolo] = prof;
        return;
    }

    // Recursão Esquerda (adiciona '0')
    if (no->esq)
    {
        codigo[prof] = '0';
        arvorehuffman_gerar_tabela_rec(no->esq, codigo, prof + 1, tabela);
    }

    // Recursão Direita (adiciona '1')
    if (no->dir)
    {
        codigo[prof] = '1';
        arvorehuffman_gerar_tabela_rec(no->dir, codigo, prof + 1, tabela);
    }
}

void arvorehuffman_gerar_tabela(Node *raiz, TabelaHuffman *tabela)
{
    if (raiz == NULL || tabela == NULL)
        return;

    // Inicializa a tabela com NULL
    for (int i = 0; i < 256; i++)
    {
        tabela->codigo[i] = NULL;
        tabela->tamanho[i] = 0;
    }

    // Buffer temporário para armazenar o caminho (profundidade máxima 256)
    char buffer_codigo[512];

    arvorehuffman_gerar_tabela_rec(raiz, buffer_codigo, 0, tabela);
}

// SERIALIZAÇÃO (SALVAR ÁRVORE)

// Função auxiliar que mantém o índice atualizado via ponteiro
int serializar_rec(Node *no, unsigned char *buffer, int tam_buffer, int *index)
{
    if (*index >= tam_buffer)
        return -1; // Estouro de buffer

    if (Node_folha(no))
    {
        // Marcador de Folha: '1'
        buffer[(*index)++] = 1;

        if (*index >= tam_buffer)
            return -1;
        // O Símbolo da folha
        buffer[(*index)++] = no->simbolo;
    }
    else
    {
        // Marcador de Nó Interno: '0'
        buffer[(*index)++] = 0;

        // Recursão para filhos
        serializar_rec(no->esq, buffer, tam_buffer, index);
        serializar_rec(no->dir, buffer, tam_buffer, index);
    }
    return *index;
}

int arvorehuffman_serializar(Node *raiz, unsigned char *buffer, int tam_buffer)
{
    if (raiz == NULL)
        return 0;
    int index = 0;
    return serializar_rec(raiz, buffer, tam_buffer, &index);
}

// DESSERIALIZAÇÃO (RECUPERAR ÁRVORE)

// Função auxiliar para manter o índice de leitura
Node *desserializar_rec(const unsigned char *buffer, int tam_buffer, int *index)
{
    if (*index >= tam_buffer)
        return NULL;

    unsigned char marcador = buffer[(*index)++];

    if (marcador == 1)
    {
        // É folha: lê o próximo byte como símbolo
        unsigned char simbolo = buffer[(*index)++];
        // Frequência é irrelevante na descompressão (pode ser 0)
        return Node_criar_folha(simbolo, 0);
    }
    else
    {
        // É nó interno: cria filhos recursivamente
        Node *esq = desserializar_rec(buffer, tam_buffer, index);
        Node *dir = desserializar_rec(buffer, tam_buffer, index);
        return Node_criar_interno(esq, dir);
    }
}

Node *arvorehuffman_desserializar(const unsigned char *buffer, int tam_buffer)
{
    if (buffer == NULL || tam_buffer <= 0)
        return NULL;
    int index = 0;
    return desserializar_rec(buffer, tam_buffer, &index);
}

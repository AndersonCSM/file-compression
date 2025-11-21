# Templates - Projeto de Compressão Huffman

## Arquivo: huffman_tree.h

```c
#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <stdint.h>

/*
 * ESTRUTURA DO NÓ DA ÁRVORE DE HUFFMAN
 * 
 * Cada nó representa um símbolo (folha) ou uma combinação (nó interno).
 * - Se é folha: armazena o byte/caractere (simbolo) e frequência
 * - Se é nó interno: aponta para dois filhos (esquerda e direita)
 * 
 * TODO: Definir a estrutura do nó com os campos necessários
 * Dica: frequência (int), símbolo/byte (unsigned char ou -1 para nó interno),
 *       ponteiros para filhos (esquerda e direita)
 */
typedef struct HuffmanNode {
    // TODO: Adicionar campos aqui
} HuffmanNode;

/*
 * ESTRUTURA PARA ARMAZENAR TABELA DE CÓDIGOS
 * 
 * Mapeia cada byte (0-255) para seu código binário em Huffman.
 * Exemplo: byte 'A' → "010", byte 'B' → "1100"
 * 
 * TODO: Definir como armazenar strings binárias para cada byte
 * Dica: Array de 256 posições (um para cada byte ASCII),
 *       cada posição contendo a string binária (ou struct com código + tamanho)
 */
typedef struct HuffmanTable {
    // TODO: Adicionar campos aqui
} HuffmanTable;

/*
 * ============= FUNÇÕES PARA CRIAR/DESTRUIR =============
 */

/**
 * Cria um novo nó folha para um byte específico
 * @param byte: o byte/caractere (0-255)
 * @param freq: frequência de ocorrência do byte
 * @return: ponteiro para o novo nó alocado
 * 
 * TODO: Implementar alocação dinâmica e inicialização
 */
HuffmanNode* huffman_node_create_leaf(unsigned char byte, int freq);

/**
 * Cria um novo nó interno (combinação de dois filhos)
 * @param left: ponteiro para filho esquerdo
 * @param right: ponteiro para filho direito
 * @return: ponteiro para o novo nó alocado
 * 
 * TODO: Implementar alocação dinâmica
 * Dica: A frequência do nó interno = frequência_esquerda + frequência_direita
 *       Um nó interno não tem byte específico (use -1 ou flag)
 */
HuffmanNode* huffman_node_create_internal(HuffmanNode* left, HuffmanNode* right);

/**
 * Libera recursivamente toda a árvore de Huffman
 * @param root: raiz da árvore
 * 
 * TODO: Implementar destruição recursiva
 * Dica: Percurso pós-ordem (filhos antes de pai)
 */
void huffman_tree_destroy(HuffmanNode* root);

/*
 * ============= FUNÇÕES PARA CONSTRUIR ÁRVORE =============
 */

/**
 * Constrói a árvore de Huffman a partir de um array de frequências
 * @param frequencies: array com 256 frequências (índice = byte)
 * @return: raiz da árvore de Huffman construída
 * 
 * TODO: Implementar algoritmo de Huffman
 * Algoritmo:
 * 1. Criar uma fila de prioridade com todos os bytes (frequência > 0)
 * 2. Enquanto houver mais de 1 nó na fila:
 *    a. Extrair os 2 nós com MENOR frequência
 *    b. Criar nó interno combinando-os
 *    c. Re-inserir na fila
 * 3. Retornar o último nó (raiz)
 * 
 * Dica: Você precisa de uma fila de prioridade (min-heap)
 *       Pode implementar manualmente ou usar vetor + ordenação
 */
HuffmanNode* huffman_tree_build(const int* frequencies);

/*
 * ============= FUNÇÕES PARA GERAR CÓDIGOS =============
 */

/**
 * Gera a tabela de códigos binários a partir da árvore
 * @param root: raiz da árvore de Huffman
 * @param table: ponteiro para estrutura que armazenará os códigos
 * 
 * TODO: Implementar geração de códigos
 * Algoritmo:
 * 1. Inicializar a tabela
 * 2. Percorrer a árvore recursivamente (DFS)
 * 3. No caminho:
 *    - Quando vai para esquerda, adiciona '0' ao código
 *    - Quando vai para direita, adiciona '1' ao código
 *    - Quando chega numa folha, armazena o código para aquele byte
 * 
 * Dica: Use string ou vetor de bits para representar cada código
 *       Armazene também o tamanho (comprimento em bits) de cada código
 */
void huffman_generate_codes(HuffmanNode* root, HuffmanTable* table);

/**
 * Função auxiliar recursiva para gerar códigos
 * @param node: nó atual no percurso
 * @param code: código binário acumulado até este ponto
 * @param table: tabela onde armazenar os resultados
 * 
 * TODO: Implementar recursivamente
 * Esta é a função que faz o trabalho pesado de DFS
 */
void huffman_generate_codes_recursive(HuffmanNode* node, const char* code, 
                                      HuffmanTable* table);

/*
 * ============= FUNÇÕES PARA SERIALIZAÇÃO =============
 */

/**
 * Serializa a árvore de Huffman para um buffer
 * Isso permite salvar a árvore no arquivo .huff para descompressão
 * @param root: raiz da árvore
 * @param buffer: buffer onde armazenar os dados serializados
 * @param buffer_size: tamanho do buffer disponível
 * @return: número de bytes escritos no buffer
 * 
 * TODO: Implementar serialização
 * Opções:
 * a) Pré-ordem (parent, esquerda, direita): mais fácil de desserializar
 * b) Tabela de códigos: alternativa mais compacta
 * 
 * Dica: Para cada nó, armazene informação que identifique se é folha ou não
 *       Se for folha, armazene o byte também
 */
int huffman_tree_serialize(HuffmanNode* root, unsigned char* buffer, int buffer_size);

/**
 * Desserializa uma árvore a partir de um buffer
 * Reconstrói a árvore original salva no arquivo .huff
 * @param buffer: buffer contendo dados serializados
 * @param buffer_size: tamanho do buffer
 * @return: raiz da árvore reconstruída
 * 
 * TODO: Implementar desserialização (reverso de serialize)
 */
HuffmanNode* huffman_tree_deserialize(const unsigned char* buffer, int buffer_size);

/*
 * ============= FUNÇÕES UTILITÁRIAS =============
 */

/**
 * Verifica se um nó é folha
 * @param node: nó a verificar
 * @return: 1 se for folha, 0 caso contrário
 * 
 * TODO: Implementar verificação simples
 * Dica: Folha = tem byte válido e filhos são NULL
 */
int huffman_is_leaf(HuffmanNode* node);

/**
 * Imprime a árvore em pré-ordem (para debug)
 * @param root: raiz da árvore
 * 
 * TODO: Implementar impressão recursiva para debug
 */
void huffman_tree_print(HuffmanNode* root);

#endif
```

---

## Arquivo: huffman_tree.c

```c
#include "huffman_tree.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
 * TODO: IMPLEMENTAR huffman_node_create_leaf
 * 
 * Passo a passo:
 * 1. Alocar memória para um novo HuffmanNode
 * 2. Verificar se a alocação foi bem-sucedida (malloc pode retornar NULL)
 * 3. Inicializar os campos:
 *    - Armazenar o byte recebido
 *    - Armazenar a frequência
 *    - Deixar filhos como NULL (é folha!)
 * 4. Retornar o ponteiro ao novo nó
 */
HuffmanNode* huffman_node_create_leaf(unsigned char byte, int freq) {
    // TODO: Implementar
    return NULL;
}

/*
 * TODO: IMPLEMENTAR huffman_node_create_internal
 * 
 * Passo a passo:
 * 1. Alocar memória para um novo HuffmanNode
 * 2. Verificar alocação
 * 3. Inicializar os campos:
 *    - Marcar como nó interno (frequência = freq_left + freq_right)
 *    - Armazenar ponteiros para filhos esquerdo e direito
 *    - Deixar byte indefinido (use -1 ou um valor especial)
 * 4. Retornar o ponteiro
 */
HuffmanNode* huffman_node_create_internal(HuffmanNode* left, HuffmanNode* right) {
    // TODO: Implementar
    return NULL;
}

/*
 * TODO: IMPLEMENTAR huffman_tree_destroy
 * 
 * Passo a passo (RECURSIVO - pós-ordem):
 * 1. Se node é NULL, retornar (caso base)
 * 2. Destruir recursivamente filho esquerdo
 * 3. Destruir recursivamente filho direito
 * 4. Liberar memória do nó atual (free)
 * 
 * Por que pós-ordem? Não pode deletar pai antes dos filhos!
 */
void huffman_tree_destroy(HuffmanNode* root) {
    // TODO: Implementar
}

/*
 * TODO: IMPLEMENTAR huffman_tree_build
 * 
 * Este é o CORAÇÃO do algoritmo de Huffman!
 * 
 * Algoritmo de Huffman (greedy):
 * 1. Criar uma fila de prioridade (min-heap) contendo todos os bytes
 *    com frequência > 0, cada um como uma folha
 * 2. Enquanto há mais de 1 elemento na fila:
 *    a. Remover os 2 elementos com MENOR frequência
 *    b. Criar novo nó interno que os combine
 *    c. Re-inserir o novo nó na fila
 * 3. O último elemento na fila é a raiz da árvore
 * 4. Retornar a raiz
 * 
 * Para fila de prioridade, você pode:
 * - Usar um array e manter ordenado (inserção O(n), remoção O(1))
 * - Usar um heap binário (ambos O(log n))
 * - Usar quicksort/mergesort cada vez (mais lento)
 * 
 * Dica: Para APRENDER, um array com qsort é mais simples!
 */
HuffmanNode* huffman_tree_build(const int* frequencies) {
    // TODO: Implementar
    return NULL;
}

/*
 * TODO: IMPLEMENTAR huffman_generate_codes
 * 
 * Função wrapper que inicializa e chama a função recursiva
 * 
 * Passo a passo:
 * 1. Inicializar a tabela (limpar todos os códigos)
 * 2. Se a árvore está vazia, retornar
 * 3. Chamar huffman_generate_codes_recursive começando da raiz
 *    com uma string inicial vazia ""
 */
void huffman_generate_codes(HuffmanNode* root, HuffmanTable* table) {
    // TODO: Implementar
}

/*
 * TODO: IMPLEMENTAR huffman_generate_codes_recursive
 * 
 * Percurso DFS (Depth-First Search) da árvore
 * 
 * Passo a passo (RECURSIVO):
 * 1. Se node é NULL, retornar (caso base)
 * 2. Se node é uma FOLHA:
 *    - Armazenar o código atual na tabela para este byte
 *    - Armazenar o tamanho do código também
 * 3. Se node NÃO é folha:
 *    - Concatenar '0' ao código e chamar recursivo para filho esquerdo
 *    - Concatenar '1' ao código e chamar recursivo para filho direito
 * 
 * Cuidado: Strings em C terminam com '\0', então implemente
 * uma forma clara de passar/montar o código (string ou vetor de bits)
 */
void huffman_generate_codes_recursive(HuffmanNode* node, const char* code, 
                                      HuffmanTable* table) {
    // TODO: Implementar
}

/*
 * TODO: IMPLEMENTAR huffman_tree_serialize
 * 
 * Serializar = transformar a árvore em bytes para salvar em arquivo
 * 
 * Existem várias abordagens:
 * 
 * Opção A: Pré-ordem com marcadores
 *   - Ao chegar em cada nó, escrever 1 byte indicando tipo:
 *     * 0x00 = Folha (seguido do byte que representa)
 *     * 0xFF = Nó interno (seguido dos filhos esquerdo e direito)
 *   - Vantagem: Fácil de desserializar
 *   - Desvantagem: Pode ser grande
 * 
 * Opção B: Apenas a tabela de frequências
 *   - Salvar os 256 bytes com suas frequências
 *   - Na descompressão, reconstruir a árvore do zero
 *   - Vantagem: Mais compacto
 *   - Desvantagem: Precisa recalcular (não é problema)
 * 
 * Escolha uma e implemente!
 */
int huffman_tree_serialize(HuffmanNode* root, unsigned char* buffer, int buffer_size) {
    // TODO: Implementar
    return 0;
}

/*
 * TODO: IMPLEMENTAR huffman_tree_deserialize
 * 
 * Desserializar = reconstruir a árvore a partir dos bytes salvos
 * 
 * Espelho de huffman_tree_serialize
 * Leia os bytes do buffer e reconstrói a árvore
 */
HuffmanNode* huffman_tree_deserialize(const unsigned char* buffer, int buffer_size) {
    // TODO: Implementar
    return NULL;
}

/*
 * TODO: IMPLEMENTAR huffman_is_leaf
 * 
 * Muito simples!
 * Retorne 1 se é folha, 0 se é nó interno
 * 
 * Como saber? Depende de como você marcou no seu struct:
 * - Se ambos filhos são NULL = folha
 * - Ou se você tem um flag "is_leaf"
 */
int huffman_is_leaf(HuffmanNode* node) {
    // TODO: Implementar
    return 0;
}

/*
 * TODO: IMPLEMENTAR huffman_tree_print (para debug)
 * 
 * Chama a função recursiva com indentação 0
 */
void huffman_tree_print(HuffmanNode* root) {
    // TODO: Implementar
    // Dica: Crie uma função auxiliar que imprima com indentação recursiva
}
```

---

**Status do Projeto (visão rápida)**

- [x] Leitura de arquivo e contagem de frequências (`src/frequencia.c`)
- [ ] Escritor/Leitor de bits (`src/auxiliar.c`) — estruturas e funções esqueleto presentes
- [ ] Construção da árvore de Huffman (`src/arvore_huffman.c`) — funções esqueleto
- [ ] Geração de tabela de códigos (`src/arvore_huffman.c`) — por implementar
- [ ] Serialização/Desserialização da árvore (`src/arvore_huffman.c`) — por implementar
- [ ] Fluxo de compressão (`src/compressor.c`) — esqueleto de função pública criado
- [ ] Fluxo de descompressão (`src/descompressor.c`) — esqueleto de função pública criado
- [ ] `src/main.c`, `src/test1.c`, `src/test2.c` — templates adicionados (uso e testes)

**Checklist detalhada de tarefas**

1. Contagem de frequências
    - Arquivo: `src/frequencia.c` — Concluído
2. Escrita/Leitura de bits
    - Arquivo: `src/auxiliar.c` e `include/auxiliar.h` — Estruturas criadas, funções principais (`escritorbits_*`/`leitorbits_*`) precisam ser implementadas. Prioridade ALTA.
3. Árvore de Huffman
    - Arquivo: `src/arvore_huffman.c` e `include/arvore_huffman.h` — Assinaturas presentes; implementação das funções de nó, construção, geração de tabela e (des)serialização faltando. Prioridade ALTA.
4. Compressor / Descompressor
    - Arquivos: `src/compressor.c`, `src/descompressor.c` — Funções públicas (`compressor_comprimir_arquivo`, `descompressor_descomprimir_arquivo`) são stubs. Precisam orquestrar: ler frequências → construir árvore → gerar tabela → serializar árvore → escrever bits.
5. Testes
    - Arquivos: `src/test1.c`, `src/test2.c` — Adicionados templates para compressão e descompressão automatizada.

**Sugestão de ordem de implementação**

1. Implementar operações de I/O de bits em `src/auxiliar.c` (Escritor/Leitor) — sem isso não é possível escrever o `.huff` corretamente.
2. Implementar construção da árvore e geração da tabela em `src/arvore_huffman.c`.
3. Implementar serialização da árvore para o cabeçalho do `.huff` e sua desserialização.
4. Preencher `compressor.c` e `descompressor.c` para orquestrar o fluxo usando as funções anteriores.
5. Rodar e ajustar `test1.c` / `test2.c` até que compressão e descompressão sejam válidas (bit-exact).

Se quiser, eu posso começar pela implementação do Escritor/Leitor de bits e depois a árvore — diga por qual parte prefere que eu inicie.


## Arquivo: compressor.c

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman_tree.h"
#include "utils.h"

/*
 * FLUXO GERAL DA COMPRESSÃO:
 * 
 * 1. Ler arquivo de entrada e contar frequências
 * 2. Construir árvore de Huffman
 * 3. Gerar tabela de códigos
 * 4. Ler arquivo novamente e codificar cada byte
 * 5. Escrever arquivo .huff com:
 *    - Tamanho original do arquivo
 *    - Árvore de Huffman (serializada)
 *    - Dados compactados (bitstream)
 */

/**
 * TODO: IMPLEMENTAR compressor_compress_file
 * 
 * @param input_filename: caminho do arquivo a comprimir
 * @param output_filename: caminho do arquivo .huff a gerar
 * @return: 1 se sucesso, 0 se erro
 * 
 * Passo a passo:
 * 
 * ETAPA 1: Contar frequências
 * ============================
 * - Abrir arquivo de entrada (modo leitura binária "rb")
 * - Ler todos os bytes e contar frequências em array[256]
 * - Fechar arquivo
 * - Se arquivo vazio, retornar erro
 * 
 * ETAPA 2: Construir árvore
 * ==========================
 * - Chamar huffman_tree_build(frequencies)
 * - Se falhar (nó NULL), retornar erro
 * 
 * ETAPA 3: Gerar tabela de códigos
 * =================================
 * - Criar estrutura HuffmanTable
 * - Chamar huffman_generate_codes(root, &table)
 * 
 * ETAPA 4: Preparar arquivo de saída
 * ===================================
 * - Obter tamanho do arquivo de entrada (fseek + ftell)
 * - Criar buffer para dados compactados (estimativa: tamanho_original / 2)
 * 
 * ETAPA 5: Codificar dados
 * =========================
 * - Abrir arquivo de entrada novamente
 * - Para cada byte lido:
 *   * Buscar o código correspondente na tabela
 *   * Escrever os bits no buffer de saída (usar utils_bit_write)
 * - Fechar arquivo de entrada
 * 
 * ETAPA 6: Escrever arquivo .huff
 * ================================
 * - Abrir arquivo de saída (modo escrita binária "wb")
 * - Escrever cabeçalho:
 *   * Tamanho original do arquivo (4 bytes)
 *   * Árvore serializada (huffman_tree_serialize)
 * - Escrever dados compactados do buffer
 * - Fechar arquivo
 * 
 * ETAPA 7: Limpeza
 * =================
 * - Destruir árvore (huffman_tree_destroy)
 * - Liberar tabela e buffers
 * - Imprimir estatísticas (tamanho original vs compactado)
 */
int compressor_compress_file(const char* input_filename, const char* output_filename) {
    // TODO: Implementar
    return 0;
}
```

---

## Arquivo: decompressor.c

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman_tree.h"
#include "utils.h"

/*
 * FLUXO GERAL DA DESCOMPRESSÃO:
 * 
 * 1. Abrir arquivo .huff
 * 2. Ler cabeçalho (tamanho original + árvore serializada)
 * 3. Reconstruir árvore de Huffman
 * 4. Ler bitstream compactado
 * 5. Percorrer árvore bit a bit, reconstruindo bytes originais
 * 6. Escrever bytes no arquivo de saída até atingir tamanho original
 */

/**
 * TODO: IMPLEMENTAR decompressor_decompress_file
 * 
 * @param input_filename: caminho do arquivo .huff
 * @param output_filename: caminho do arquivo original a gerar
 * @return: 1 se sucesso, 0 se erro
 * 
 * Passo a passo:
 * 
 * ETAPA 1: Abrir arquivo .huff
 * =============================
 * - Abrir arquivo .huff (modo leitura binária "rb")
 * - Se não conseguir, retornar erro
 * 
 * ETAPA 2: Ler cabeçalho
 * ======================
 * - Ler tamanho original (4 bytes)
 * - Ler tamanho da árvore serializada (você precisa armazenar isso!)
 * - Ler dados serializados da árvore em buffer temporário
 * 
 * ETAPA 3: Reconstruir árvore
 * =============================
 * - Chamar huffman_tree_deserialize(buffer_arvore, tamanho_arvore)
 * - Se falhar (NULL), retornar erro
 * 
 * ETAPA 4: Ler bitstream compactado
 * ==================================
 * - Ler todos os bytes restantes do arquivo .huff
 * - Armazenar em buffer (esses são os dados compactados)
 * 
 * ETAPA 5: Decodificar dados
 * =============================
 * - Abrir arquivo de saída (modo escrita binária "wb")
 * - Inicializar ponteiro na raiz da árvore
 * - Para cada bit no bitstream:
 *   * Se bit = 0, ir para filho esquerdo
 *   * Se bit = 1, ir para filho direito
 *   * Se chegar em folha, escrever o byte no arquivo e voltar à raiz
 * - Repetir até escrever `tamanho_original` bytes
 * - Fechar arquivo de saída
 * 
 * ETAPA 6: Limpeza
 * =================
 * - Destruir árvore
 * - Liberar buffers
 * - Fechar arquivo de entrada
 */
int decompressor_decompress_file(const char* input_filename, const char* output_filename) {
    // TODO: Implementar
    return 0;
}
```

---

## Arquivo: utils.h

```c
#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

/*
 * UTILITÁRIOS GENÉRICOS PARA O PROJETO
 * Estas funções NÃO dependem de Huffman especificamente
 */

/*
 * ============= MANIPULAÇÃO DE BITS =============
 */

/**
 * Estrutura para facilitar escrita de bits em um buffer
 * 
 * Problema: Não podemos escrever bits soltos em um arquivo
 * Solução: Acumular bits em um byte, depois escrever quando cheio
 * 
 * TODO: Definir estrutura com:
 * - Buffer para bytes sendo preenchidos
 * - Posição do bit atual no byte
 * - Buffer de saída principal
 * - Posição no buffer de saída
 */
typedef struct BitWriter {
    // TODO: Adicionar campos
} BitWriter;

/**
 * Cria um novo BitWriter
 * @param buffer: buffer onde será escrito
 * @param capacity: tamanho máximo do buffer
 * @return: novo BitWriter inicializado
 */
BitWriter* bitwriter_create(unsigned char* buffer, int capacity);

/**
 * Escreve um bit no BitWriter
 * @param writer: BitWriter
 * @param bit: 0 ou 1
 * 
 * TODO: Implementar
 * Lógica:
 * - Se byte atual tem 8 bits já escritos, mover para próximo byte
 * - Escrever o bit na posição correta do byte
 * - Incrementar contador de bits
 */
void bitwriter_write_bit(BitWriter* writer, int bit);

/**
 * Escreve uma string de bits (código Huffman)
 * @param writer: BitWriter
 * @param code: string com '0' e '1'
 * 
 * TODO: Implementar
 * Simplesmente chama bitwriter_write_bit para cada caractere
 */
void bitwriter_write_code(BitWriter* writer, const char* code);

/**
 * Finaliza a escrita (completa o último byte com zeros se necessário)
 * @param writer: BitWriter
 * @return: número total de bytes escritos
 */
int bitwriter_finish(BitWriter* writer);

/**
 * Libera o BitWriter
 */
void bitwriter_destroy(BitWriter* writer);

/*
 * ============= LEITURA DE BITS =============
 */

/**
 * Estrutura para facilitar leitura de bits de um buffer
 * Espelho de BitWriter
 */
typedef struct BitReader {
    // TODO: Adicionar campos (buffer, posição, etc)
} BitReader;

/**
 * Cria um novo BitReader
 * @param buffer: buffer a ler
 * @param size: tamanho do buffer
 * @return: novo BitReader inicializado
 */
BitReader* bitreader_create(const unsigned char* buffer, int size);

/**
 * Lê um bit do BitReader
 * @param reader: BitReader
 * @return: 0 ou 1
 */
int bitreader_read_bit(BitReader* reader);

/**
 * Verifica se chegou ao final do buffer
 * @param reader: BitReader
 * @return: 1 se fim, 0 caso contrário
 */
int bitreader_eof(BitReader* reader);

/**
 * Libera o BitReader
 */
void bitreader_destroy(BitReader* reader);

/*
 * ============= UTILITÁRIOS DE ARQUIVO =============
 */

/**
 * Obtém o tamanho de um arquivo
 * @param filename: caminho do arquivo
 * @return: tamanho em bytes, ou -1 se erro
 * 
 * TODO: Implementar usando fopen, fseek, ftell, fclose
 * Dica: Abra, faça seek para final (SEEK_END), pegue posição, feche
 */
long file_get_size(const char* filename);

/**
 * Lê arquivo inteiro para buffer
 * @param filename: caminho do arquivo
 * @param buffer: buffer onde armazenar
 * @param max_size: tamanho máximo do buffer
 * @return: número de bytes lidos, ou -1 se erro
 */
int file_read_all(const char* filename, unsigned char* buffer, int max_size);

/*
 * ============= DEBUG E IMPRESSÃO =============
 */

/**
 * Imprime um buffer em hexadecimal (para debug)
 * @param label: rótulo para impressão
 * @param buffer: buffer a imprimir
 * @param size: quantidade de bytes a imprimir
 */
void print_hex(const char* label, const unsigned char* buffer, int size);

/**
 * Imprime estatísticas de compressão
 * @param original_size: tamanho original
 * @param compressed_size: tamanho compactado
 */
void print_compression_stats(long original_size, long compressed_size);

#endif
```

---

## Arquivo: utils.c

```c
#include "utils.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
 * TODO: IMPLEMENTAR BitWriter
 * 
 * Problema prático:
 * - Arquivo precisa de bytes completos (8 bits)
 * - Huffman gera códigos com tamanhos variáveis
 * - Solução: Acumular bits até ter 8, depois escrever como byte
 */

BitWriter* bitwriter_create(unsigned char* buffer, int capacity) {
    // TODO: Implementar
    return NULL;
}

void bitwriter_write_bit(BitWriter* writer, int bit) {
    // TODO: Implementar
    // Lógica:
    // 1. Se já preencheu 8 bits no byte atual, guardar byte e começar novo
    // 2. Colocar o bit na posição correta (bit shifting!)
    // 3. Incrementar contador de bits deste byte
}

void bitwriter_write_code(BitWriter* writer, const char* code) {
    // TODO: Implementar
    // Simples: para cada caractere em code, chamar bitwriter_write_bit
}

int bitwriter_finish(BitWriter* writer) {
    // TODO: Implementar
    // Se houver bits soltos (menos de 8 no último byte), preencher com zeros
    // Retornar total de bytes escritos
    return 0;
}

void bitwriter_destroy(BitWriter* writer) {
    // TODO: Implementar
    free(writer);
}

/*
 * TODO: IMPLEMENTAR BitReader
 * 
 * Espelho de BitWriter
 * Ao descomprimir, precisamos ler exatamente os bits que foram escritos
 */

BitReader* bitreader_create(const unsigned char* buffer, int size) {
    // TODO: Implementar
    return NULL;
}

int bitreader_read_bit(BitReader* reader) {
    // TODO: Implementar
    // Lógica:
    // 1. Se passou por todos os bits do byte atual, ir para próximo
    // 2. Extrair o bit da posição correta
    // 3. Incrementar posição
    // 4. Retornar 0 ou 1
    return -1;
}

int bitreader_eof(BitReader* reader) {
    // TODO: Implementar
    // Retornar 1 se chegou ao final do buffer
    return 0;
}

void bitreader_destroy(BitReader* reader) {
    // TODO: Implementar
    free(reader);
}

/*
 * TODO: IMPLEMENTAR file_get_size
 * 
 * Técnica:
 * 1. fopen(filename, "rb")
 * 2. fseek(arquivo, 0, SEEK_END)    // vai para o final
 * 3. ftell(arquivo)                  // retorna posição (= tamanho)
 * 4. fclose(arquivo)
 */
long file_get_size(const char* filename) {
    // TODO: Implementar
    return -1;
}

int file_read_all(const char* filename, unsigned char* buffer, int max_size) {
    // TODO: Implementar
    return -1;
}

void print_hex(const char* label, const unsigned char* buffer, int size) {
    // TODO: Implementar (opcional, só para debug)
    printf("%s: ", label);
    for (int i = 0; i < size && i < 16; i++) {
        printf("%02X ", buffer[i]);
    }
    if (size > 16) printf("...");
    printf("\n");
}

void print_compression_stats(long original_size, long compressed_size) {
    // TODO: Implementar (opcional)
    if (original_size == 0) return;
    double ratio = (1.0 - (double)compressed_size / original_size) * 100;
    printf("Original: %ld bytes\n", original_size);
    printf("Compactado: %ld bytes\n", compressed_size);
    printf("Taxa de compressão: %.2f%%\n", ratio);
}
```

---

## Arquivo: main.c (exemplo de orquestração)

```c
#include <stdio.h>
#include <string.h>

// Você vai criar estes arquivos
// #include "huffman_tree.h"
// #include "compressor.h"
// #include "decompressor.h"

// Funções que você deve implementar
// int compressor_compress_file(const char* input, const char* output);
// int decompressor_decompress_file(const char* input, const char* output);

int main(int argc, char* argv[]) {
    /*
     * TODO: Implementar main que demonstra o uso
     * 
     * Argumentos esperados:
     * - argv[0]: nome do programa
     * - argv[1]: comando ("compress" ou "decompress")
     * - argv[2]: arquivo de entrada
     * - argv[3]: arquivo de saída
     * 
     * Exemplo de uso:
     * ./huffman compress animacao.tex animacao.huff
     * ./huffman decompress animacao.huff animacao_recuperado.tex
     */
    
    if (argc != 4) {
        printf("Uso: %s <compress|decompress> <entrada> <saída>\n", argv[0]);
        return 1;
    }
    
    const char* command = argv[1];
    const char* input_file = argv[2];
    const char* output_file = argv[3];
    
    if (strcmp(command, "compress") == 0) {
        printf("Compactando %s -> %s\n", input_file, output_file);
        // if (compressor_compress_file(input_file, output_file)) {
        //     printf("Sucesso!\n");
        // } else {
        //     printf("Erro na compactação\n");
        //     return 1;
        // }
    } 
    else if (strcmp(command, "decompress") == 0) {
        printf("Descompactando %s -> %s\n", input_file, output_file);
        // if (decompressor_decompress_file(input_file, output_file)) {
        //     printf("Sucesso!\n");
        // } else {
        //     printf("Erro na descompactação\n");
        //     return 1;
        // }
    } 
    else {
        printf("Comando inválido: %s\n", command);
        return 1;
    }
    
    return 0;
}
```

---

## Dicas Importantes Resumidas

### 1. **Estruturas de Dados Críticas**

```c
// Você precisa definir:
typedef struct {
    unsigned char byte;      // Qual byte/símbolo
    int frequency;           // Quantas vezes aparece
    struct HuffmanNode *left, *right;  // Filhos
} HuffmanNode;

// E tabela de códigos:
typedef struct {
    char* code[256];         // Código para cada byte
    int code_length[256];    // Tamanho em bits de cada código
} HuffmanTable;
```

### 2. **Fila de Prioridade Simples**

Para o algoritmo de Huffman, você precisa de uma estrutura que sempre retorna o elemento com MENOR frequência. Opções:

a) **Array simples com qsort** (mais fácil para aprender):
```c
// Array de HuffmanNode*
// Cada vez que precisa de 2 menores:
//   - qsort(array, count, sizeof(...), comparador)
//   - Pega os dois primeiros
```

b) **Heap binário** (mais eficiente):
```c
// Implementar sift-up e sift-down
```

### 3. **Manipulação de Bits Crítica**

```c
// Para escrever bits em um byte:
byte |= (bit << posicao);

// Para ler bits de um byte:
int bit = (byte >> posicao) & 1;

// Isso é essencial para BitWriter e BitReader!
```

### 4. **Ordem de Implementação Sugerida**

1. **huffman_tree.h** - Defina estruturas
2. **utils.c** - BitWriter e BitReader (mais simples, testa primeiro)
3. **huffman_tree.c** - Criação/destruição de nós
4. **huffman_tree.c** - huffman_tree_build (com fila de prioridade simples)
5. **huffman_tree.c** - huffman_generate_codes (recursivo)
6. **huffman_tree.c** - serialize/deserialize
7. **compressor.c** - Orquestração
8. **decompressor.c** - Orquestração
9. **main.c** - Teste tudo junto

### 5. **Testando Gradualmente**

```c
// Teste cada função à medida que implementa:

int frequencies[256] = {0};
frequencies['a'] = 5;
frequencies['b'] = 9;
frequencies['c'] = 12;

HuffmanNode* root = huffman_tree_build(frequencies);
huffman_tree_print(root);  // Ver se está correto

HuffmanTable table;
huffman_generate_codes(root, &table);
// Verificar se 'c' (mais frequente) tem código mais curto que 'a'
```

---

## Checklist de Implementação

- [ ] Define HuffmanNode e HuffmanTable
- [ ] Implementa huffman_node_create_leaf
- [ ] Implementa huffman_node_create_internal
- [ ] Implementa huffman_tree_destroy
- [ ] Implementa huffman_tree_build com fila de prioridade
- [ ] Implementa huffman_generate_codes
- [ ] Implementa BitWriter (escrever bits)
- [ ] Implementa BitReader (ler bits)
- [ ] Implementa serialize/deserialize
- [ ] Implementa compressor_compress_file
- [ ] Implementa decompressor_decompress_file
- [ ] Testa com arquivo pequeno primeiro
- [ ] Testa compressão e descompressão completas

---

Agora você tem um roteiro completo! Comece implementando os TODOs um a um. Se tiver dúvidas sobre um específico, avise qual e ajudo com explicações detalhadas de algoritmo sem dar o código pronto.

Boa sorte com o projeto! 🚀

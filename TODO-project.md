# Projeto de Compressão Huffman - Status

## Status do Projeto
- [x] **Estruturas de Dados** (`include/huffman_tree.h`)
    - [x] Definição de `HuffmanNode`
    - [x] Definição de `HuffmanTable`
- [x] **Manipulação de Bits** (`src/auxiliar.c`)
    - [x] `BitWriter` (Escrita de bits)
    - [x] `BitReader` (Leitura de bits)
- [x] **Árvore de Huffman** (`src/arvore_huffman.c`)
    - [x] Criação de nós (folha e interno)
    - [x] Construção da árvore (MinHeap)
    - [x] Geração de códigos (Tabela)
    - [x] Serialização e Desserialização
    - [x] Liberação de memória
- [x] **Compressor** (`src/compressor.c`)
    - [x] Contagem de frequências
    - [x] Cabeçalho do arquivo (Tamanho + Árvore)
    - [x] Escrita do corpo compactado
    - [x] Tratamento de arquivos vazios
- [x] **Descompressor** (`src/descompressor.c`)
    - [x] Leitura do cabeçalho
    - [x] Reconstrução da árvore
    - [x] Decodificação do corpo
    - [x] Tratamento de arquivos vazios
- [x] **Testes e Validação**
    - [x] `test1.c` (Teste básico)
    - [x] `test2.c` (Teste de integridade)
    - [x] `test3.c` (Debug e visualização)
- [x] **Documentação**
    - [x] `README.md` atualizado
    - [x] `Makefile` configurado

## Próximos Passos (Opcionais)
- [ ] Otimizar uso de memória na árvore
- [ ] Adicionar interface de linha de comando mais robusta (argparse)
- [ ] Implementar barra de progresso

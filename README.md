# Projeto: Compressão de Arquivo com Árvore de Huffman

Este repositório contém código-fonte para um projeto acadêmico (ED2) cujo objetivo é comprimir e descomprimir arquivos usando a codificação de Huffman.

## Autores
ANDERSON CARLOS DE SILVA MORAIS
JOÃO PEDRO FERNANDES DE AQUINO
MARÍLIA FÔNSECA ANDRADE

## Visão geral

O sistema implementa o algoritmo de Huffman completo, incluindo:
- Leitura e análise de frequência de bytes.
- Construção de Árvore de Huffman usando MinHeap.
- Geração de códigos de prefixo variáveis.
- Manipulação de bits para escrita compactada.
- Serialização da árvore no cabeçalho do arquivo.
- Descompressão completa recuperando o arquivo original.



## Estrutura do repositório

- `compressao.c` — Código completo para compressão (inclui função principal e lógica de compressão).
- `descompressao.c` — Código completo para descompressão (inclui função principal e lógica de descompressão).
- `arvore_huffman.c` / `arvore_huffman.h` — Estruturas de dados (Árvore de Huffman e MinHeap).
- `auxiliar.c` / `auxiliar.h` — Manipulação de bits, arquivos e utilidades auxiliares.
- `frequencia.c` / `frequencia.h` — Contagem de estatísticas de frequência de bytes.
- `Makefile` — Automação de compilação para compressão e descompressão.
- `README.md` — Este arquivo de documentação.


## Como compilar e executar

O projeto possui um `Makefile` configurado para facilitar a compilação e uso. Execute na raiz do projeto:

### Para gerar o executável de compressão:
```bash
make compressao
./main
# Isso irá ler animacao.tex e gerar animacao.huff
```

### Para gerar o executável de descompressão:
```bash
make descompressao
./main
# Isso irá ler animacao.huff e gerar animacao.tex
```

### Para limpar (remover o executável):
```bash
make clean
```

## Detalhes da Implementação

- **MinHeap**: Utilizado para selecionar eficientemente os nós de menor frequência durante a construção da árvore.
- **BitWriter/Reader**: Implementação customizada para manipular buffers de bits, permitindo escrever códigos de tamanho variável (ex: 3 bits, 12 bits) no arquivo binário.
- **Formato do Arquivo (.huff)**:
  1. `int` (4 bytes): Tamanho da árvore serializada.
  2. `bytes[...]`: Árvore serializada (Pre-order: '1'+byte para folha, '0' para nó interno).
  3. `long` (8 bytes): Tamanho do arquivo original (para saber quando parar de ler bits).
  4. `bytes[...]`: Dados comprimidos.

## Status do Projeto

- [x] Contagem de frequências
- [x] Estrutura de MinHeap e Árvore
- [x] Geração de Tabela de Códigos
- [x] Serialização/Desserialização da Árvore
- [x] Manipulação de Bits (Leitura/Escrita)
- [x] Compressão e Descompressão funcionais
- [x] Tratamento de arquivos vazios e erros de I/O




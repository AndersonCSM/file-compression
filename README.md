# Projeto: Compressão de Arquivo com Árvore de Huffman

Este repositório contém código-fonte para um projeto acadêmico (ED2) cujo objetivo é comprimir e descomprimir arquivos usando a codificação de Huffman.

## Autores
ANDERSON CARLOS DA SILVA MORAIS

JOÃO PEDRO FERNANDES DE AQUINO

MARÍLIA FONSÊCA ANDRADE

## Visão geral

O sistema implementa o algoritmo de Huffman completo, incluindo:
- Leitura e análise de frequência de bytes.
- Construção de Árvore de Huffman usando MinHeap.
- Geração de códigos de prefixo variáveis.
- Manipulação de bits para escrita compactada.
- Serialização da árvore no cabeçalho do arquivo.
- Descompressão completa recuperando o arquivo original.

## Estrutura do repositório

- `include/` — Headers do projeto (`arvore_huffman.h`, `auxiliar.h`, `frequencia.h`).
- `src/` — Código fonte da implementação.
  - `compressor.c`: Lógica de compressão.
  - `descompressor.c`: Lógica de descompressão.
  - `arvore_huffman.c`: Estruturas de dados (Árvore e Heap).
  - `auxiliar.c`: Manipulação de bits e arquivos.
  - `frequencia.c`: Contagem de estatísticas.
- `output/` — Diretório de saída (contém `bin/` para executáveis e `obj/` para objetos).
- `data/` — Arquivos de exemplo.

## Como compilar

O projeto possui um `Makefile` configurado. Para compilar, execute na raiz do projeto:

### Linux / MinGW (Windows com Make)
```bash
make
# ou
mingw32-make
```

### Windows (GCC direto)
Caso não tenha o `make`, compile manualmente:
```cmd
mkdir output\bin
gcc -Wall -Wextra -O2 -I./include src/main.c src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c src/frequencia.c -o output/bin/huffman.exe
```

## Como usar

O executável `huffman` (ou `huffman.exe` no Windows) aceita comandos via linha de comando.

### Opção 1: Usando Make (Recomendado)
```bash
# Compactar
make run ARGS="c data/animacao.tex output/animacao.huff"

# Descompactar
make run ARGS="d output/animacao.huff output/animacao_recuperado.tex"
```

### Opção 2: Executando diretamente

#### Compactar
```bash
./output/bin/huffman c <arquivo_entrada> <arquivo_saida>
```
Exemplo Windows:
```cmd
.\output\bin\huffman.exe c data\animacao.tex output\animacao.huff
```

#### Descompactar
```bash
./output/bin/huffman d <arquivo_entrada> <arquivo_saida>
```
Exemplo Windows:
```cmd
.\output\bin\huffman.exe d output\animacao.huff output\animacao_recuperado.tex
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




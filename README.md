# Huffman File Compression Project
---

## English

### Overview
This repository contains the source code for an academic project (Data Structures II) whose goal is to compress and decompress files using Huffman coding.

### Authors
- ANDERSON CARLOS DA SILVA MORAIS
- JOÃO PEDRO FERNANDES DE AQUINO
- MARÍLIA FONSÊCA ANDRADE

### Features
The system implements the full Huffman algorithm, including:
- Byte frequency reading and analysis.
- Huffman Tree construction using a MinHeap.
- Variable-length prefix code generation.
- Bit manipulation for compact writing.
- Tree serialization in the file header.
- Full decompression, recovering the original file.

### Repository Structure
- `include/` — Project headers (`arvore_huffman.h`, `auxiliar.h`, `frequencia.h`).
- `src/` — Implementation source code.
  - `compressor.c`: Compression logic.
  - `descompressor.c`: Decompression logic.
  - `arvore_huffman.c`: Data structures (Tree and Heap).
  - `auxiliar.c`: Bit and file manipulation.
  - `frequencia.c`: Frequency statistics counting.
- `output/` — Output directory (contains `bin/` for executables and `obj/` for object files).
- `data/` — Sample files.

### How to Build
The project has a configured `Makefile`. To build it, run from the project root:

#### Linux / MinGW (Windows with Make)
```bash
make
# or
mingw32-make
```

#### Windows (direct GCC)
If you don't have `make`, compile manually:
```cmd
mkdir output\bin
gcc -Wall -Wextra -O2 -I./include src/main.c src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c src/frequencia.c -o output/bin/huffman.exe
```

### How to Use
The `huffman` executable (or `huffman.exe` on Windows) accepts commands via the command line.

#### Option 1: Using Make (Recommended)
```bash
# Compress
make run ARGS="c data/animacao.tex output/animacao.huff"

# Decompress
make run ARGS="d output/animacao.huff output/animacao_recuperado.tex"
```

#### Option 2: Running directly
**Compress**
```bash
./output/bin/huffman c <input_file> <output_file>
```
Windows example:
```cmd
.\output\bin\huffman.exe c data\animacao.tex output\animacao.huff
```

**Decompress**
```bash
./output/bin/huffman d <input_file> <output_file>
```
Windows example:
```cmd
.\output\bin\huffman.exe d output\animacao.huff output\animacao_recuperado.tex
```

### Implementation Details
- **MinHeap**: Used to efficiently select the lowest-frequency nodes during tree construction.
- **BitWriter/Reader**: Custom implementation for handling bit buffers, allowing variable-length codes (e.g., 3 bits, 12 bits) to be written to the binary file.
- **File Format (`.huff`)**:
  1. `int` (4 bytes): Size of the serialized tree.
  2. `bytes[...]`: Serialized tree (pre-order: `'1'` + byte for a leaf, `'0'` for an internal node).
  3. `long` (8 bytes): Size of the original file (to know when to stop reading bits).
  4. `bytes[...]`: Compressed data.

### Project Status
- [x] Frequency counting
- [x] MinHeap and Tree structure
- [x] Code table generation
- [x] Tree serialization/deserialization
- [x] Bit manipulation (read/write)
- [x] Working compression and decompression
- [x] Handling of empty files and I/O errors

---

## Português

### Visão geral
Este repositório contém código-fonte para um projeto acadêmico (ED2) cujo objetivo é comprimir e descomprimir arquivos usando a codificação de Huffman.

### Autores
- ANDERSON CARLOS DA SILVA MORAIS
- JOÃO PEDRO FERNANDES DE AQUINO
- MARÍLIA FONSÊCA ANDRADE

### Funcionalidades
O sistema implementa o algoritmo de Huffman completo, incluindo:
- Leitura e análise de frequência de bytes.
- Construção de Árvore de Huffman usando MinHeap.
- Geração de códigos de prefixo variáveis.
- Manipulação de bits para escrita compactada.
- Serialização da árvore no cabeçalho do arquivo.
- Descompressão completa recuperando o arquivo original.

### Estrutura do repositório
- `include/` — Headers do projeto (`arvore_huffman.h`, `auxiliar.h`, `frequencia.h`).
- `src/` — Código fonte da implementação.
  - `compressor.c`: Lógica de compressão.
  - `descompressor.c`: Lógica de descompressão.
  - `arvore_huffman.c`: Estruturas de dados (Árvore e Heap).
  - `auxiliar.c`: Manipulação de bits e arquivos.
  - `frequencia.c`: Contagem de estatísticas.
- `output/` — Diretório de saída (contém `bin/` para executáveis e `obj/` para objetos).
- `data/` — Arquivos de exemplo.

### Como compilar
O projeto possui um `Makefile` configurado. Para compilar, execute na raiz do projeto:

#### Linux / MinGW (Windows com Make)
```bash
make
# ou
mingw32-make
```

#### Windows (GCC direto)
Caso não tenha o `make`, compile manualmente:
```cmd
mkdir output\bin
gcc -Wall -Wextra -O2 -I./include src/main.c src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c src/frequencia.c -o output/bin/huffman.exe
```

### Como usar
O executável `huffman` (ou `huffman.exe` no Windows) aceita comandos via linha de comando.

#### Opção 1: Usando Make (Recomendado)
```bash
# Compactar
make run ARGS="c data/animacao.tex output/animacao.huff"

# Descompactar
make run ARGS="d output/animacao.huff output/animacao_recuperado.tex"
```

#### Opção 2: Executando diretamente
**Compactar**
```bash
./output/bin/huffman c <arquivo_entrada> <arquivo_saida>
```
Exemplo Windows:
```cmd
.\output\bin\huffman.exe c data\animacao.tex output\animacao.huff
```

**Descompactar**
```bash
./output/bin/huffman d <arquivo_entrada> <arquivo_saida>
```
Exemplo Windows:
```cmd
.\output\bin\huffman.exe d output\animacao.huff output\animacao_recuperado.tex
```

### Detalhes da Implementação
- **MinHeap**: Utilizado para selecionar eficientemente os nós de menor frequência durante a construção da árvore.
- **BitWriter/Reader**: Implementação customizada para manipular buffers de bits, permitindo escrever códigos de tamanho variável (ex: 3 bits, 12 bits) no arquivo binário.
- **Formato do Arquivo (.huff)**:
  1. `int` (4 bytes): Tamanho da árvore serializada.
  2. `bytes[...]`: Árvore serializada (Pre-order: `'1'` + byte para folha, `'0'` para nó interno).
  3. `long` (8 bytes): Tamanho do arquivo original (para saber quando parar de ler bits).
  4. `bytes[...]`: Dados comprimidos.

### Status do Projeto
- [x] Contagem de frequências
- [x] Estrutura de MinHeap e Árvore
- [x] Geração de Tabela de Códigos
- [x] Serialização/Desserialização da Árvore
- [x] Manipulação de Bits (Leitura/Escrita)
- [x] Compressão e Descompressão funcionais
- [x] Tratamento de arquivos vazios e erros de I/O

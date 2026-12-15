# Huffman File Compression

## Abstract

This repository contains a **C** implementation of lossless file compression and decompression using **Huffman coding**, developed for the Data Structures II course. It computes byte frequencies, builds an optimal prefix tree with a binary **MinHeap**, serializes the tree in the `.huff` file header, writes variable-length bit codes via a custom bit buffer, and reconstructs the original file losslessly. The repository is released under the **MIT License**.

---

## Introdução

Implementação em linguagem **C** de um compressor e descompressor de arquivos sem perdas baseado na **codificação de Huffman**, com construção da árvore via `MinHeap`, serialização do cabeçalho binário `.huff` e manipulação direta de bits.

---

## Estrutura do Repositório

```text
file-compression/
├── LICENSE                # Licença MIT
├── Makefile               # Regras de compilação e execução
├── README.md              # Documentação técnica e guia de uso
├── include/               # Cabeçalhos arvore_huffman.h, auxiliar.h e frequencia.h
├── src/                   # Implementação em C do compressor, descompressor e MinHeap
├── data/                  # Arquivos de amostra para testes de compressão
└── tests/                 # Casos de teste do projeto
```

---

## Funcionalidades

- Leitura e análise de frequência de bytes;
- Construção da Árvore de Huffman por meio de `MinHeap`;
- Geração de tabela de códigos de prefixo de comprimento variável;
- Manipulação de bits em buffer dedicado para leitura e escrita compactada;
- Serialização da árvore no cabeçalho do arquivo `.huff` e recuperação integral na descompressão;
- Tratamento de arquivos vazios e erros de entrada e saída.

---

## Como Compilar e Executar

### Compilação com `Makefile`

```bash
git clone https://github.com/AndersonCSM/file-compression.git
cd file-compression
make
```

### Compressão e Descompressão

```bash
make run ARGS="c data/animacao.tex output/animacao.huff"
make run ARGS="d output/animacao.huff output/animacao_recuperado.tex"
```

Execução direta do binário compilado:

```bash
./output/bin/huffman c data/animacao.tex output/animacao.huff
./output/bin/huffman d output/animacao.huff output/animacao_recuperado.tex
```

---

## Formato Binário `.huff`

1. `int` de 4 bytes: tamanho da árvore serializada;
2. `bytes[...]`: árvore serializada em pré-ordem, com `'1'` seguido do byte para folha e `'0'` para nó interno;
3. `long` de 8 bytes: tamanho exato do arquivo original;
4. `bytes[...]`: fluxo de bits comprimidos.

---

## Autores

- Anderson Carlos da Silva Morais;
- João Pedro Fernandes de Aquino;
- Marília Fonsêca Andrade.

---

## Licença

Este repositório está licenciado sob a **Licença MIT**, disponível em [`LICENSE`](LICENSE).

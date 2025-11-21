# File Compression Project — Huffman Coding

This project was developed for the **Data Structures II (ED2)** course. Its objective is to implement a **file compression and decompression system using Huffman trees**.

Contributors:
1. ANDERSON CARLOS DA SILVA MORAIS
2. JOÃO PEDRO FERNANDES DE AQUINO
3. MARÍLIA FONSÊCA ANDRADE

## Overview

Huffman compression is a classic technique that reduces file size by associating smaller binary codes with more frequent bytes.

This project implements the complete compression process, including:

- Reading the input file
- Counting byte frequency
- Building the Huffman tree
- Generating the code table
- Encoding and writing the compressed file (`.huff`)
- Decompression and reconstruction of the original file


## Features

- **Frequency count:** identifies the occurrence of each byte in the file.
- **Huffman tree:** dynamically built based on the frequencies.
- **Code table:** generates the *byte → binary code* mapping.
- **Compression:** transforms the original content into an optimized binary stream.
- **`.huff` file:** contains:
  - original file size,
  - the code table,
  - compressed data.
- **Decompression:** restores the original file from the stored structure.

## Project Structure
```
├── src/
│ ├── huffman_tree.c
│ ├── huffman_tree.h
│ ├── compressor.c
│ ├── decompressor.c
│ └── utils.c
├── animacao.tex
├── animacao.huff
└── README.md
```
## How to use

xx

---
---


# Projeto de compressão de arquivo - árvore de Huffman

Este projeto foi desenvolvido para a disciplina de **Estruturas de Dados II (ED2)** e tem como objetivo implementar um sistema de **compressão e descompressão de arquivos utilizando árvores de Huffman**.

Colaboradores:
1. ANDERSON CARLOS DA SILVA MORAIS
2. JOÃO PEDRO FERNANDES DE AQUINO
3. MARÍLIA FONSÊCA ANDRADE

## Descrição Geral

A compressão por Huffman é uma técnica clássica que reduz o tamanho de arquivos ao associar códigos binários menores a bytes mais frequentes.

Este projeto implementa o processo completo de compressão, incluindo:

- Leitura do arquivo de entrada  
- Contagem da frequência dos bytes  
- Construção da árvore de Huffman  
- Geração da tabela de códigos  
- Codificação e escrita do arquivo comprimido (`.huff`)  
- Descompressão e reconstrução do arquivo original  


## Funcionalidades

- **Contagem de frequência:** identifica a ocorrência de cada byte no arquivo.  
- **Árvore de Huffman:** construída dinamicamente a partir das frequências.  
- **Tabela de códigos:** gera o mapeamento *byte → código binário*.  
- **Compressão:** transforma o conteúdo original em um fluxo binário otimizado.  
- **Arquivo `.huff`:** contém:
  - tamanho original do arquivo,
  - tabela de códigos,
  - dados comprimidos.  
- **Descompressão:** restaura o arquivo original a partir da estrutura armazenada.  

## Estrutura do Projeto 
```
├── include/
│ ├── frequencia.h
│ ├── arvore_huffman.h
│ ├── auxiliar.h
├── src/
│ ├── arvore_huffman.c
│ ├── compressor.c
│ ├── decompressor.c
│ └── auxiliar.c
├── animacao.tex
├── animacao.huff
└── README.md


```

## Estrutura Completa
arvore_huffman.h/c - Toda a lógica da árvore, com comentários explicando cada função

compressor.c - Orquestração do fluxo de compressão, passo a passo

descompressor.c - Orquestração do fluxo de descompressão

auxiliar.h/c - Manipulação de bits (BitWriter/BitReader) essencial para o projeto

main.c - Exemplo de como orquestrar tudo


## Como usar


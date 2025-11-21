# Projeto: Compressão de Arquivo com Árvore de Huffman

Este repositório contém código-fonte para um projeto acadêmico (ED2) cujo objetivo é comprimir e descomprimir arquivos usando a codificação de Huffman.

## Visão geral (resumida)

O fluxo básico do sistema é:
- Ler o arquivo original
- Contar as frequências de cada byte
- Construir a árvore de Huffman a partir das frequências
- Gerar a tabela de códigos (byte → código binário)
- Codificar os dados e gravar um arquivo `.huff` com um cabeçalho (tamanho original + árvore/tabela) e os dados comprimidos
- Descompactar lendo o cabeçalho, desserializando a árvore e decodificando o fluxo de bits

## Estrutura do repositório

Principais diretórios/arquivos:
- `include/` — headers: `arvore_huffman.h`, `auxiliar.h`, `frequencia.h`
- `src/` — implementações: `arvore_huffman.c`, `auxiliar.c`, `frequencia.c`, `compressor.c`, `descompressor.c`, `lerArquivos.c`, `lerBit.c`, `main.c`, `test1.c`, `test2.c`
- `data/animacao.tex` — arquivo de exemplo a ser comprimido

## Etapas do projeto (separadas)

1) Contagem de frequências
- Leitura do arquivo e contagem de ocorrência de cada byte (0–255).
```
mapa_de_frequencias = novo Mapa() // Ex: {256 entradas, todas com 0}

arquivo = abrir("animacao.tex", "modo_binario")

enquanto (byte = arquivo.ler_um_byte()):
    se byte == FIM_DO_ARQUIVO:
        quebrar_loop
    
    mapa_de_frequencias[byte] = mapa_de_frequencias[byte] + 1

fechar(arquivo)

retorne mapa_de_frequencias
```

2) Construção da árvore de Huffman
- A partir do vetor de frequências, construir a árvore ótima (min-heap / seleção repetida). Nós folhas representam bytes com frequência > 0.

3) Geração da tabela de códigos
- Percorrer a árvore e gerar para cada byte o código binário (string de '0'/'1' ou vetor de bits).

4) Serialização do cabeçalho
- Gravar no arquivo `.huff` um cabeçalho contendo o tamanho original (em bytes) e uma representação serializada da árvore (ou tabela)

5) Escrita dos dados comprimidos
- Releitura do arquivo, substituição de cada byte por seu código e escrita bit a bit no arquivo de saída

6) Descompressão
- Ler o cabeçalho, desserializar a árvore, ler o fluxo de bits e percorrer a árvore para recuperar bytes

## O que já existe no repositório (resumo rápido)

- Implementado: `src/frequencia.c` — leitura de arquivo e contagem de frequências; utilitários de criação/destruição estão presentes.
- Parciais/Esqueleto: `src/auxiliar.c` — há funções de impressão e estatísticas implementadas; funções de leitura/escrita de bits ainda são esqueleto (TODOs).
- Parciais/Esqueleto: `src/arvore_huffman.c` — cabeçalhos e assinaturas existem, mas a maioria das funções (criação de nós, construção, serialização, geração de tabela) está por implementar.
- Parciais/Esqueleto: `src/compressor.c` e `src/descompressor.c` — funções públicas existem (`compressor_comprimir_arquivo`, `descompressor_descomprimir_arquivo`) mas estão vazias (esqueleto de fluxo).

## Como compilar (exemplo com `gcc` no Windows/CMD)

Abra `cmd.exe` no diretório do projeto e execute algo como:

```cmd
cd src
gcc -Wall -Wextra -O2 -I.. -o huffman.exe arvore_huffman.c auxiliar.c frequencia.c compressor.c descompressor.c lerArquivos.c lerBit.c main.c
```

Observação: os nomes dos arquivos/flags podem ser ajustados conforme necessidades. O `Makefile` atual está configurado para uma parte do projeto (ver `Makefile`).

## Uso (templates)

1) Executável principal (exemplo `huffman.exe`):

```cmd
huffman.exe c animacao.tex animacao.huff   # compacta
huffman.exe d animacao.huff animacao_restaurado.tex  # descompacta
```

2) Há também arquivos de teste `src/test1.c` e `src/test2.c` que demonstram uso básico (compressão e descompressão). Eles são utilitários de apoio durante o desenvolvimento.

## Próximos passos recomendados

1. Implementar Escritor/Leitor de bits em `src/auxiliar.c` (`EscritorBits`/`LeitorBits`).
2. Implementar construção da árvore e geração da tabela em `src/arvore_huffman.c`.
3. Serializar a árvore para o cabeçalho e desserializar na descompressão.
4. Completar `compressor.c` e `descompressor.c` para orquestrar o fluxo (usar as funções acima).
5. Testes: usar `src/test1.c` e `src/test2.c` para validar compressão/descompressão com `data/animacao.tex`.

Se quiser, eu posso implementar (passo a passo) cada um desses itens; diga qual você prefere priorizar.



#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

/*
 * Teste 1: Compactação
 * Executar uma chamada simples para `compressor_arquivo` usando um
 * arquivo de exemplo, verificar o resultado e imprimir uma mensagem
 * sucinta no console.
 *
 * Uso embutido neste repositório
 * - Entrada padrão: "data/animacao.tex"
 * - Saída padrão:  "output/files/animacao.huff"
 *
 * Códigos de retorno (resumo, conforme src/compressor.c):
 * 1   -> sucesso
 * -1   -> falha ao alocar recursos de frequência
 * -2   -> falha ao ler arquivo de entrada
 * -3   -> falha ao construir árvore de Huffman
 * -4   -> falha na serialização da árvore
 * -5   -> erro de I/O ao abrir arquivos
 * -6   -> falha ao criar escritor de bits
 */

// Usa o compressor para compactar data/animacao.tex -> data/animacao.huff
int compressor_arquivo(const char *entrada, const char *saida);

int main()
{

	/*Esta função testa de "caminho feliz"da compactação. Ela estabelece os arquivos
	de entrada e saída e chama a função principal da biblioteca e verifica o código
	de retorno para assegurar queo procedimento fundamental para a criação do arquivo
	.huff seja realizado sem falhas.*/

	// Dedine os arquivos de entrada e saída
	const char *entrada = "data/animacao.tex";
	const char *saida = "output/files/animacao.huff";

	// Chama o compressor
	printf("Executando Test1: compactar %s -> %s\n", entrada, saida);
	// Executa a compressão
	int ok = compressor_arquivo(entrada, saida);
	// Verifica o resultado
	if (ok == 1) // sucesso
		printf("Teste1: Compressão executada (verifique %s)\n", saida);
	else // falha
		printf("Teste1: Compressão falhou (Código: %d)\n", ok);
	return 0;
}

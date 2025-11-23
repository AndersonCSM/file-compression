#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/auxiliar.h"

/*
 * Teste 4: Interface de Linha de Comando (CLI)
 * Ponto de entrada do programa. É responsável por interpretar os argumentos
 * passados pelo terminal (argv) e decidir qual operação executar:
 * compactação ('c') ou descompactação ('d').
 *
 * Uso:
 * ./huffman <c|d> <arquivo_entrada> <arquivo_saida>
 */

// Prototypes das funções públicas (implementadas em compressor.c / descompressor.c)
int compressor_arquivo(const char *entrada, const char *saida);
int descompressor_arquivo(const char *entrada, const char *saida);

void usage(const char *prog)
{
	/*Esta função auxiliar mostra a mensagem de ajuda no console. Ajuda a guiar o 
	usuário quanto à sintaxe adequada para a execução se os argumentos apresentados 
	forem inválidos.*/

	// Exibe instruções de uso
	printf("Uso: %s <c|d> <arquivo_entrada> <arquivo_saida>\n", prog);
	printf("  c = compactar, d = descompactar\n");
}

int main(int argc, char *argv[])
{
	/*Função principal (entry point) do programa. Ela é encarregada de verificar a validade 
	dos argumentos da linha de comando, determinar o modo de operação selecionado 
	(compactação ou descompactação) e atribuir a execução à função adequada.*/

	// Verifica número de argumentos
	if (argc < 4)
	{
		usage(argv[0]); // Mostra ajuda
		return 1;
	}

	// Captura argumentos forncecidos
	char modo = argv[1][0]; // 'c' ou 'd'
	const char *entrada = argv[2]; // arquivo de entrada
	const char *saida = argv[3]; // arquivo de saída

	// Executa conforme o modo selecionado
	if (modo == 'c')
	{
		printf("Compactando '%s' -> '%s'...\n", entrada, saida);
		int ok = compressor_arquivo(entrada, saida); // Chama o compressor
		if (ok == 1) // Sucesso
			printf("Compressão finalizada com sucesso.\n");
		else // Falha
			printf("Erro durante a compressão. Código: %d\n", ok);
	}
	else if (modo == 'd') // Descompressão
	{
		printf("Descompactando '%s' -> '%s'...\n", entrada, saida); // Chama o descompressor
		int ok = descompressor_arquivo(entrada, saida); // Chama o descompressor
		if (ok == 1) // Sucesso
			printf("Descompressão finalizada com sucesso.\n");
		else // Falha
			printf("Erro durante a descompressão. Código: %d\n", ok);
	}
	else // Modo inválido 
	{
		usage(argv[0]); // Mostra ajuda
		return 1;
	}

	return 0;
}

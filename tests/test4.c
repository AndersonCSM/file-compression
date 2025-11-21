#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/auxiliar.h"

// Prototypes das funções públicas (implementadas em compressor.c / descompressor.c)
int compressor_arquivo(const char *entrada, const char *saida);
int descompressor_arquivo(const char *entrada, const char *saida);

void usage(const char *prog)
{
	printf("Uso: %s <c|d> <arquivo_entrada> <arquivo_saida>\n", prog);
	printf("  c = compactar, d = descompactar\n");
}

int main(int argc, char *argv[])
{
	if (argc < 4)
	{
		usage(argv[0]);
		return 1;
	}

	char modo = argv[1][0];
	const char *entrada = argv[2];
	const char *saida = argv[3];

	if (modo == 'c')
	{
		printf("Compactando '%s' -> '%s'...\n", entrada, saida);
		int ok = compressor_arquivo(entrada, saida);
		if (ok == 1)
			printf("Compressão finalizada com sucesso.\n");
		else
			printf("Erro durante a compressão. Código: %d\n", ok);
	}
	else if (modo == 'd')
	{
		printf("Descompactando '%s' -> '%s'...\n", entrada, saida);
		int ok = descompressor_arquivo(entrada, saida);
		if (ok == 1)
			printf("Descompressão finalizada com sucesso.\n");
		else
			printf("Erro durante a descompressão. Código: %d\n", ok);
	}
	else
	{
		usage(argv[0]);
		return 1;
	}

	return 0;
}

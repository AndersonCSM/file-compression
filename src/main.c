#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/auxiliar.h"
#include "../include/frequencia.h"

// Prototypes das funções públicas (implementadas em compressor.c / descompressor.c)
int compressor_comprimir_arquivo(const char* entrada, const char* saida);
int descompressor_descomprimir_arquivo(const char* entrada, const char* saida);

void usage(const char* prog) {
	printf("Uso: %s <c|d> <arquivo_entrada> <arquivo_saida>\n", prog);
	printf("  c = compactar, d = descompactar\n");
}

int main(int argc, char* argv[]) {
	if (argc < 4) {
		usage(argv[0]);
		return 1;
	}

	char modo = argv[1][0];
	const char* entrada = argv[2];
	const char* saida = argv[3];

	if (modo == 'c') {
		printf("Compactando '%s' -> '%s'...\n", entrada, saida);
		int ok = compressor_comprimir_arquivo(entrada, saida);
		if (ok) printf("Compressão finalizada com sucesso.\n");
		else printf("Erro durante a compressão. Verifique implementações.\n");
	} else if (modo == 'd') {
		printf("Descompactando '%s' -> '%s'...\n", entrada, saida);
		int ok = descompressor_descomprimir_arquivo(entrada, saida);
		if (ok) printf("Descompressão finalizada com sucesso.\n");
		else printf("Erro durante a descompressão. Verifique implementações.\n");
	} else {
		usage(argv[0]);
		return 1;
	}

	return 0;
}


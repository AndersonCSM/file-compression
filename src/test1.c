#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

// Usa o compressor para compactar data/animacao.tex -> data/animacao.huff
int compressor_comprimir_arquivo(const char* entrada, const char* saida);

int main() {
	const char* entrada = "../data/animacao.tex";
	const char* saida = "../data/animacao.huff";

	printf("Executando Test1: compactar %s -> %s\n", entrada, saida);
	int ok = compressor_comprimir_arquivo(entrada, saida);
	if (ok) printf("Teste1: Compressão executada (verifique %s)\n", saida);
	else printf("Teste1: Compressão falhou (verifique implementações)\n");
	return 0;
}


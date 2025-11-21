#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

// Usa o descompressor para restaurar data/animacao.huff -> data/animacao_restaurado.tex
int descompressor_descomprimir_arquivo(const char* entrada, const char* saida);

int main() {
	const char* entrada = "../data/animacao.huff";
	const char* saida = "../data/animacao_restaurado.tex";

	printf("Executando Test2: descompactar %s -> %s\n", entrada, saida);
	int ok = descompressor_descomprimir_arquivo(entrada, saida);
	if (ok) printf("Teste2: Descompressão executada (verifique %s)\n", saida);
	else printf("Teste2: Descompressão falhou (verifique implementações)\n");
	return 0;
}


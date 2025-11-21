#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

// Usa o descompressor para restaurar data/animacao.huff -> data/animacao_restaurado.tex
int descompressor_arquivo(const char *entrada, const char *saida);

int main()
{
	const char *entrada = "output/files/animacao.huff";
	const char *saida = "output/files/animacao_restaurado.tex";

	printf("Executando Test2: descompactar %s -> %s\n", entrada, saida);
	int ok = descompressor_arquivo(entrada, saida);
	if (ok == 1)
		printf("Teste2: Descompressão executada (verifique %s)\n", saida);
	else
		printf("Teste2: Descompressão falhou (Código: %d)\n", ok);
	return 0;
}

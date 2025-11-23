#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

/*
 * Teste 2: Descompactação
 * Executar a operação inversa (restore) em um arquivo previamente 
 * compactado, verificando se a função de descompressão consegue
 * reconstruir o arquivo original sem erros.
 *
 * Uso
 * - Entrada: "output/files/animacao.huff"
 * - Saída:   "output/files/animacao_restaurado.tex"
 */

// Usa o descompressor para restaurar data/animacao.huff -> data/animacao_restaurado.tex
int descompressor_arquivo(const char *entrada, const char *saida);

int main()
{
	/*Esta função realiza o teste de descompressão.Ela estabelece os diretórios para os 
	arquivos de entrada e saída e invoca a função encarregado de recuperar o arquivo original 
	e verifica se o retorno indica sucesso (1) ou erro, exibindo o resultado no console*/

	// Define os arquivos de entrada 
	const char *entrada = "output/files/animacao.huff";
	// Define os arquivos de saida
	const char *saida = "output/files/animacao_restaurado.tex";

	// Chama o descompressor
	printf("Executando Test2: descompactar %s -> %s\n", entrada, saida);
	// Executa a descompressão
	int ok = descompressor_arquivo(entrada, saida); 
	if (ok == 1) // Sucesso
		printf("Teste2: Descompressão executada (verifique %s)\n", saida);
	else // Falha
		printf("Teste2: Descompressão falhou (Código: %d)\n", ok);
	return 0;
}

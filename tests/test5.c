#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

int main()
{
    printf("Executando Test5: Teste de Leitura de Arquivos e Frequencia\n");

    FrequenciaCaracteres *freq = frequencia_criar();

    if (freq == NULL)
    {
        printf("Erro ao criar estrutura de frequências\n");
        return 1;
    }

    // Tenta ler o arquivo de exemplo (ajustando o caminho se necessário)
    const char *arquivo = "../data/animacao.tex";

    // Verifica se o arquivo existe antes de tentar ler (para dar mensagem melhor)
    FILE *f = fopen(arquivo, "r");
    if (!f)
    {
        // Tenta caminho local caso esteja rodando da raiz
        arquivo = "data/animacao.tex";
        f = fopen(arquivo, "r");
    }
    if (f)
        fclose(f);

    printf("Lendo arquivo: %s\n", arquivo);

    if (frequencia_lerArquivo(freq, arquivo))
    {
        frequencia_imprimir(freq, arquivo);
    }
    else
    {
        printf("Falha ao ler arquivo %s\n", arquivo);
    }

    frequencia_destruir(freq);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include "../include/auxiliar.h"

/*
 * Teste 5: Teste de Leitura e Frequência
 * Validar isoladamente o módulo de contagem de frequência, garantindo
 * que o programa consiga localizar, abrir e ler o arquivo byte a byte
 * antes de tentar construir a árvore de Huffman.
 */

int main()
{
    /*Esta função realiza um teste de integridade na leitura de arquivos. Ela aplica uma estratégia de 
    fallback para localizar o arquivo de dados (esteja sendo executado a partir da pasta tests/ ou da raiz), 
    preenche a estrutura de  frequências e mostra o resultado no console.*/

    printf("Executando Test5: Teste de Leitura de Arquivos e Frequencia\n");

    // Cria estrutura de frequências
    FrequenciaCaracteres *freq = frequencia_criar();

    // Verifica criação
    if (freq == NULL) // Valida a alocação de memória
    {
        printf("Erro ao criar estrutura de frequências\n");
        return 1;
    }

    // Tenta ler o arquivo de exemplo (ajustando o caminho se necessário)
    const char *arquivo = "../data/animacao.tex";

    // Verifica se o arquivo existe antes de tentar ler (para dar mensagem melhor)
    FILE *f = fopen(arquivo, "r"); // Tenta abrir
    if (!f) // Falha
    {
        // Tenta caminho local caso esteja rodando da raiz
        arquivo = "data/animacao.tex";
        f = fopen(arquivo, "r"); // Tenta abrir
    }
    if (f) // Sucesso
        fclose(f);

    printf("Lendo arquivo: %s\n", arquivo);

    // Lê o arquivo e preenche as frequências
    if (frequencia_lerArquivo(freq, arquivo)) // Sucesso
    {
        frequencia_imprimir(freq, arquivo); // Imprime as frequências
    }
    else // Falha
    {
        printf("Falha ao ler arquivo %s\n", arquivo); // Mensagem de erro
    }

    frequencia_destruir(freq); // Limpa
    return 0;
}

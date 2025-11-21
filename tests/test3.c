#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/arvore_huffman.h"
#include "../include/auxiliar.h"

/*
 * Teste 3: Debugging Completo
 * Este teste demonstra o funcionamento passo-a-passo do algoritmo de Huffman,
 * exibindo as estruturas internas (Frequências, Árvore, Tabela de Códigos)
 * para fins didáticos e de verificação.
 */

int main()
{
    const char *arquivo_entrada = "data/animacao.tex";
    // const char *arquivo_saida = "data/animacao_debug.huff";

    printf("=== INICIO DO TESTE DE DEBUG (Test3) ===\n\n");

    // 1. Contagem de Frequências
    printf("[1] Analisando frequencias do arquivo: %s\n", arquivo_entrada);
    FrequenciaCaracteres *freq = frequencia_criar();
    if (!freq)
    {
        printf("Erro ao criar estrutura de frequencia.\n");
        return 1;
    }

    if (!frequencia_lerArquivo(freq, arquivo_entrada))
    {
        printf("Erro ao ler arquivo de entrada.\n");
        frequencia_destruir(freq);
        return 1;
    }

    // Exibe as frequências (apenas caracteres com freq > 0)
    frequencia_imprimir(freq, arquivo_entrada);
    printf("\n");

    // 2. Construção da Árvore de Huffman
    printf("[2] Construindo Arvore de Huffman...\n");
    const int *lista_freq = frequencia_obter(freq);
    Node *raiz = arvorehuffman_construir(lista_freq);

    if (!raiz)
    {
        printf("Erro ao construir arvore (arquivo vazio?).\n");
        frequencia_destruir(freq);
        return 1;
    }

    // Exibe a estrutura da árvore
    arvorehuffman_imprimir(raiz);
    printf("\n");

    // 3. Geração da Tabela de Códigos
    printf("[3] Gerando Tabela de Codigos...\n");
    TabelaHuffman tabela = {0};
    arvorehuffman_gerar_tabela(raiz, &tabela);

    printf("Tabela de Codigos Gerada:\n");
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i])
        {
            // Exibe caractere (se imprimível) e seu código binário
            if (i >= 32 && i <= 126)
                printf("Char '%c' (0x%02X): %s (%d bits)\n", i, i, (char *)tabela.codigo[i], tabela.tamanho[i]);
            else
                printf("Char '?' (0x%02X): %s (%d bits)\n", i, (char *)tabela.codigo[i], tabela.tamanho[i]);
        }
    }
    printf("\n");

    // 4. Serialização da Árvore (Simulação)
    printf("[4] Testando Serializacao da Arvore...\n");
    unsigned char buffer_arvore[4096];
    int tam_arvore = arvorehuffman_serializar(raiz, buffer_arvore, sizeof(buffer_arvore));
    printf("Tamanho da arvore serializada: %d bytes\n", tam_arvore);
    printf("Dados serializados (Hex): ");
    imprimir_hex("Arvore", buffer_arvore, tam_arvore);
    printf("\n");

    // 5. Compressão (Simulação de escrita)
    printf("[5] Simulando Compressao (apenas calculo de tamanho)...\n");
    long tamanho_original = arquivo_obter_tamanho(arquivo_entrada);
    long bits_totais = 0;

    // Recalcula bits totais baseado na tabela
    for (int i = 0; i < 256; i++)
    {
        if (lista_freq[i] > 0)
        {
            bits_totais += (long)lista_freq[i] * tabela.tamanho[i];
        }
    }
    long bytes_compactados = (bits_totais + 7) / 8; // Teto da divisão por 8

    printf("Tamanho Original: %ld bytes\n", tamanho_original);
    printf("Tamanho Estimado dos Dados Compactados: %ld bytes\n", bytes_compactados);
    printf("Tamanho do Cabecalho (aprox): %ld bytes (4 + %d + 8)\n", (long)(sizeof(int) + tam_arvore + sizeof(long)), tam_arvore);

    long total_final = sizeof(int) + tam_arvore + sizeof(long) + bytes_compactados;
    printf("Tamanho Final Estimado: %ld bytes\n", total_final);
    printf("Taxa de Compressao: %.2f%%\n", (1.0 - (double)total_final / tamanho_original) * 100.0);

    // Limpeza
    printf("\n[6] Limpeza de Memoria...\n");
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i])
            free(tabela.codigo[i]);
    }
    arvorehuffman_destruir(raiz);
    frequencia_destruir(freq);

    printf("=== FIM DO TESTE DE DEBUG ===\n");
    return 0;
}

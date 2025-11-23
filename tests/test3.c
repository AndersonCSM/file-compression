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

    /*Esta função executa um fluxo integral de diagnóstico do algoritmo. Ela realiza, em sequência, a contagem de 
    frequências e a construção da árvore, criação da tabela de códigos e simulação do processo de compressão.
    O objetivo não é criar o arquivo final, mas exibir no console o estado interno de cada estrutura para fins de 
    verificação acadêmica.*/

    // Define o arquivo para análise do debug
    const char *arquivo_entrada = "data/animacao.tex";
    // const char *arquivo_saida = "data/animacao_debug.huff";

    printf("=== INICIO DO TESTE DE DEBUG (Test3) ===\n\n");

    // 1. Contagem de Frequências
    // Cria a estrutura de freqências e lê o arquivo
    printf("[1] Analisando frequencias do arquivo: %s\n", arquivo_entrada);
    // Cria estrutura de frequências
    FrequenciaCaracteres *freq = frequencia_criar();
    if (!freq) // Verifica criação
    {
        printf("Erro ao criar estrutura de frequencia.\n"); // Falha
        return 1; 
    }

    if (!frequencia_lerArquivo(freq, arquivo_entrada)) // Lê o arquivo
    {
        printf("Erro ao ler arquivo de entrada.\n"); // Falha
        frequencia_destruir(freq); // Limpa
        return 1;
    }

    // Exibe as frequências (apenas caracteres com freq > 0)
    frequencia_imprimir(freq, arquivo_entrada); // Função de impressão 
    printf("\n"); // Linha em branco para separar seções

    // 2. Construção da Árvore de Huffman
    printf("[2] Construindo Arvore de Huffman...\n"); 
    // Obtém o array de frequências
    const int *lista_freq = frequencia_obter(freq); 
    // Constrói a árvore
    Node *raiz = arvorehuffman_construir(lista_freq);

    if (!raiz) // Verifica criação
    {
        printf("Erro ao construir arvore (arquivo vazio?).\n"); // Falha
        frequencia_destruir(freq); // Limpa
        return 1;
    }

    // Exibe a estrutura da árvore
    // Função impressão da árvore
    arvorehuffman_imprimir(raiz);
    // Linha em branco para separar seções
    printf("\n");

    // 3. Geração da Tabela de Códigos
    printf("[3] Gerando Tabela de Codigos...\n");
    // Cria a tabela
    TabelaHuffman tabela = {0}; // Inicializa com zeros
    // Gera a tabela a partir da árvore
    arvorehuffman_gerar_tabela(raiz, &tabela); // Preenche a tabela

    printf("Tabela de Codigos Gerada:\n");
    for (int i = 0; i < 256; i++) // Percorre todos os possíveis bytes
    {
        if (tabela.codigo[i]) // Se existe
        {
            // Exibe caractere (se imprimível) e seu código binário
            if (i >= 32 && i <= 126) // Verifica se é imprimível 
                printf("Char '%c' (0x%02X): %s (%d bits)\n", i, i, (char *)tabela.codigo[i], tabela.tamanho[i]); // Imprimível
            else
                printf("Char '?' (0x%02X): %s (%d bits)\n", i, (char *)tabela.codigo[i], tabela.tamanho[i]); // Não imprimível
        }
    }
    printf("\n");

    // 4. Serialização da Árvore (Simulação)
    // Serializa a árvore em um buffer
    printf("[4] Testando Serializacao da Arvore...\n");
    unsigned char buffer_arvore[4096]; // Buffer arbitrario
    // Serializa 
    int tam_arvore = arvorehuffman_serializar(raiz, buffer_arvore, sizeof(buffer_arvore)); // Tamanho retornado
    printf("Tamanho da arvore serializada: %d bytes\n", tam_arvore);
    printf("Dados serializados (Hex): "); 
    // Imprime em hexadecimal 
    imprimir_hex("Arvore", buffer_arvore, tam_arvore);
    printf("\n");

    // 5. Compressão (Simulação de escrita)
    // Simula a compressão contando o tamanho final
    printf("[5] Simulando Compressao (apenas calculo de tamanho)...\n");
    // Obtém tamanho original
    long tamanho_original = arquivo_obter_tamanho(arquivo_entrada);
    long bits_totais = 0; // Contador de bits

    // Recalcula bits totais baseado na tabela
    for (int i = 0; i < 256; i++) // Para cada byte
    {
        if (lista_freq[i] > 0) // Se apareceu no arquivo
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
    // Libera as strings da tabela
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i]) // Se alocada
            free(tabela.codigo[i]); // Libera
    }
    arvorehuffman_destruir(raiz); // Libera árvore
    frequencia_destruir(freq); // Libera frequência

    printf("=== FIM DO TESTE DE DEBUG ===\n"); // Finaliza
    return 0;
}

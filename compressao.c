#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore_huffman.h"
#include "auxiliar.h"

// --- INÍCIO: Código de compressor.c ---
int compressor_arquivo(const char *entrada, const char *saida)
{
    /*
    Esta função compacta o arquivo de entrada usando o algoritmo de Huffman e gera um arquivo de saída (.huff).
    Primeiro calcula as frequências dos bytes do arquivo de entrada, constrói a árvore de Huffman a partir dessas frequências
    e gera a tabela de códigos binários para cada byte. Em seguida serializa a árvore de Huffman
    e grava-a no início do arquivo de saída junto com o tamanho do arquivo original; depois relê o arquivo de entrada,
    codifica cada byte usando a tabela de Huffman e escreve os bits compactados no arquivo de saída,
    garantindo que o último byte seja corretamente finalizado e escrito. Por fim libera toda a memória alocada e fecha os arquivos.
    Parâmetros: entrada — caminho do arquivo a ser compactado; saida — caminho do arquivo de saída compactado.
    Retorno: 1 em caso de sucesso, valor negativo em caso de erro.
    */
    // Calcular frequências
    FrequenciaCaracteres *freq = frequencia_criar();
    if (!freq)
        return -1;
    if (!frequencia_lerArquivo(freq, entrada))
    {
        frequencia_destruir(freq);
        return -2;
    }

    long tamanho_original = arquivo_obter_tamanho(entrada);
    if (tamanho_original == 0)
    {
        // Arquivo vazio: cria arquivo de saída com cabeçalho indicando 0 bytes
        FILE *fout = fopen(saida, "wb");
        if (fout)
        {
            int tam_arv = 0;
            fwrite(&tam_arv, sizeof(int), 1, fout);
            fwrite(&tamanho_original, sizeof(long), 1, fout);
            fclose(fout);
            frequencia_destruir(freq);
            return 1;
        }
        else
        {
            frequencia_destruir(freq);
            return -5;
        }
    }

    const int *frequencias = frequencia_obter(freq);

    // Construir árvore de Huffman
    Node *raiz = arvorehuffman_construir(frequencias);
    if (!raiz)
    {
        frequencia_destruir(freq);
        return -3;
    }

    // Gera a tabela de códigos
    TabelaHuffman tabela = {0};
    arvorehuffman_gerar_tabela(raiz, &tabela);

    // Serializa a árvore
    unsigned char arv_serializada[4096]; // tamanho arbitrário, ajustar se necessário
    int tam_arv = arvorehuffman_serializar(raiz, arv_serializada, sizeof(arv_serializada));
    if (tam_arv <= 0)
    {
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -4;
    }

    // Abrir os arquivos
    FILE *fin = fopen(entrada, "rb");
    FILE *fout = fopen(saida, "wb");
    if (!fin || !fout)
    {
        if (fin)
            fclose(fin);
        if (fout)
            fclose(fout);
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -5;
    }

    // escrever a árvore serializada e tamanho do arquivo original
    fwrite(&tam_arv, sizeof(int), 1, fout);
    fwrite(arv_serializada, 1, tam_arv, fout);
    fwrite(&tamanho_original, sizeof(long), 1, fout);

    // preparar o buffer e o escritor de bits
    unsigned char buffer[4096];
    EscritorBits *escritor = escritorbits_criar(buffer, sizeof(buffer));
    if (!escritor)
    {
        fclose(fin);
        fclose(fout);
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -6;
    }

    // ler arquivo de entrada e escrever bits compactados
    int c;
    while ((c = fgetc(fin)) != EOF)
    {
        const char *codigo = (const char *)tabela.codigo[c];
        if (codigo)
        {
            escritorbits_escrever_codigo(escritor, codigo);
            // Se buffer cheio, escreve no arquivo
            if (escritor->byte_atual >= escritor->capacidade - 256)
            { // margem de segurança
                fwrite(buffer, 1, escritor->byte_atual, fout);
                escritor->byte_atual = 0;
            }
        }
    }
    // escrever bytes restantes
    int bytes_finais = escritorbits_finalizar(escritor);
    if (bytes_finais > 0)
    {
        fwrite(buffer, 1, bytes_finais, fout);
    }

    // Limpeza
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i])
        {
            free(tabela.codigo[i]);
        }
    }
    escritorbits_destruir(escritor);
    fclose(fin);
    fclose(fout);
    arvorehuffman_destruir(raiz);
    frequencia_destruir(freq);

    return 1;
}
// --- FIM: Código de compressor.c ---

int main()
{
    // Compressão fixa: animacao.tex -> animacao.huff
    int ok = compressor_arquivo("animacaoIndividual.tex", "animacaoIndividual.huff");
    if (ok == 1)
    {
        printf("Compressão finalizada com sucesso.\n");

        // === NOVO: Salvar a árvore em arquivo .txt ===
        FrequenciaCaracteres *freq = frequencia_criar();
        if (freq && frequencia_lerArquivo(freq, "animacaoIndividual.tex"))
        {
            const int *frequencias = frequencia_obter(freq);
            Node *raiz = arvorehuffman_construir(frequencias);

            if (raiz)
            {
                // Salvar árvore em formato texto (.txt)
                arvorehuffman_salvar_txt("animacaoIndividual_arvore.txt", raiz);

                // Também salva em formato binário (.arv) se preferir
                arvorehuffman_salvar_arquivo("animacaoIndividual.arv", raiz);

                arvorehuffman_destruir(raiz);
            }

            frequencia_destruir(freq);
        }
        // === FIM: Código para salvar árvore ===

        // Calcula taxa de compressão
        FILE *fin = fopen("animacaoIndividual.tex", "rb");
        FILE *fout = fopen("animacaoIndividual.huff", "rb");
        if (fin && fout)
        {
            fseek(fin, 0, SEEK_END);
            long tamanho_original = ftell(fin);
            fclose(fin);
            fseek(fout, 0, SEEK_END);
            long tamanho_compactado = ftell(fout);
            fclose(fout);
            if (tamanho_original > 0)
            {
                double taxa = 100.0 * ((double)tamanho_compactado / tamanho_original);
                printf("Razão de compressão: %.2f%%\n", taxa);
                printf("Tamanho original: %ld bytes\n", tamanho_original);
                printf("Tamanho compactado: %ld bytes\n", tamanho_compactado);
            }
        }
    }
    else
    {
        printf("Erro durante a compressão. Código: %d\n", ok);
    }
    return (ok == 1) ? 0 : 1;
}
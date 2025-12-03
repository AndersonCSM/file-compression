#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore_huffman.h"
#include "auxiliar.h"

// --- INÍCIO: Código de descompressor.c ---
int descompressor_arquivo(const char *entrada, const char *saida)
{
    /*
    Essa função descompacta um arquivo usando a árvore de Huffman. Ela lê o cabeçalho com a árvore serializada e o tamanho original,
    reconstrói a árvore, depois percorre bit a bit os dados compactados navegando pela árvore até encontrar folhas (símbolos)
    e escreve o arquivo descompactado.
    Parâmetros: entrada (arquivo .huff), saida (arquivo descompactado).
    Retorna 1 se bem-sucedido ou 0 em caso de erro.
    */

    // Abrir arquivos
    FILE *fin = fopen(entrada, "rb");
    FILE *fout = fopen(saida, "wb");
    if (!fin || !fout)
    {
        if (fin)
            fclose(fin);
        if (fout)
            fclose(fout);
        return 0;
    }

    // ler cabeçalho: tamanho da árvore, árvore serializada, tamanho original
    int tam_arv = 0;
    if (fread(&tam_arv, sizeof(int), 1, fin) != 1)
    {
        fclose(fin);
        fclose(fout);
        return 0;
    }

    // Se tam_arv for 0, assume arquivo vazio ou especial
    if (tam_arv == 0)
    {
        long tamanho_original = 0;
        if (fread(&tamanho_original, sizeof(long), 1, fin) == 1)
        {
            // Se tamanho original for 0, sucesso (arquivo vazio)
            if (tamanho_original == 0)
            {
                fclose(fin);
                fclose(fout);
                return 1;
            }
        }
        // Se chegou aqui, algo está errado com o formato
        fclose(fin);
        fclose(fout);
        return 0;
    }

    unsigned char arv_serializada[4096];
    if (fread(arv_serializada, 1, tam_arv, fin) != (size_t)tam_arv)
    {
        fclose(fin);
        fclose(fout);
        return 0;
    }
    long tamanho_original = 0;
    if (fread(&tamanho_original, sizeof(long), 1, fin) != 1)
    {
        fclose(fin);
        fclose(fout);
        return 0;
    }

    // desserializar árvore
    Node *raiz = arvorehuffman_desserializar(arv_serializada, tam_arv);
    if (!raiz)
    {
        fclose(fin);
        fclose(fout);
        return 0;
    }

    // ler todo o arquivo compactado em memória (pode ser otimizado para arquivos grandes)
    fseek(fin, 0, SEEK_END);
    long pos_fim = ftell(fin);
    fseek(fin, sizeof(int) + tam_arv + sizeof(long), SEEK_SET);
    long dados_compactados = pos_fim - ftell(fin);
    unsigned char *dados = (unsigned char *)malloc(dados_compactados);
    if (!dados)
    {
        arvorehuffman_destruir(raiz);
        fclose(fin);
        fclose(fout);
        return 0;
    }
    fread(dados, 1, dados_compactados, fin);

    // inicializar leitor de bits
    LeitorBits *leitor = leitorbits_criar(dados, dados_compactados);
    if (!leitor)
    {
        free(dados);
        arvorehuffman_destruir(raiz);
        fclose(fin);
        fclose(fout);
        return 0;
    }

    // decodificar bits e escrever bytes
    long escritos = 0;
    while (escritos < tamanho_original)
    {
        Node *no = raiz;
        // caminha na árvore até folha
        while (!Node_folha(no))
        {
            int bit = leitorbits_ler_bit(leitor);
            if (bit < 0)
            {
                break;
            }
            if (bit == 0)
                no = no->esq;
            else
                no = no->dir;
        }
        if (Node_folha(no))
        {
            fputc(no->simbolo, fout);
            escritos++;
        }
        else
        {
            break;
        }
    }

    if (escritos < tamanho_original)
    {
        leitorbits_destruir(leitor);
        free(dados);
        arvorehuffman_destruir(raiz);
        fclose(fin);
        fclose(fout);
        return 0;
    }

    // limpeza
    leitorbits_destruir(leitor);
    free(dados);
    arvorehuffman_destruir(raiz);
    fclose(fin);
    fclose(fout);

    return 1;
}
// --- FIM: Código de descompressor.c ---

int main()
{
    // === OPÇÃO 1: Descompressão tradicional (árvore no .huff) ===
    int ok = descompressor_arquivo("animacao.huff", "animacao.tex");

    // === OPÇÃO 2: Descompressão usando arquivo .arv separado ===
    // Descomente para usar:
    /*
    Node *raiz = arvorehuffman_carregar_arquivo("animacaoIndividual.arv");
    if (raiz) {
        printf("Árvore carregada com sucesso!\n");
        arvorehuffman_imprimir(raiz);
        arvorehuffman_destruir(raiz);
    }
    */

    if (ok == 1)
    {
        printf("Descompressão finalizada com sucesso.\n");
        // Calcula taxa de recuperação
        FILE *forig = fopen("animacao.tex", "rb");
        FILE *fcomp = fopen("animacao.huff", "rb");
        if (forig && fcomp)
        {
            fseek(forig, 0, SEEK_END);
            long tamanho_recuperado = ftell(forig);
            fclose(forig);
            fseek(fcomp, 0, SEEK_END);
            long tamanho_compactado = ftell(fcomp);
            fclose(fcomp);
            if (tamanho_compactado > 0)
            {
                double taxa = 100.0 * ((double)tamanho_recuperado / tamanho_compactado);
                printf("Razão de expansão: %.2f%%\n", taxa);
                printf("Tamanho recuperado: %ld bytes\n", tamanho_recuperado);
                printf("Tamanho compactado: %ld bytes\n", tamanho_compactado);
            }
        }
    }
    else
    {
        printf("Erro durante a descompressão. Código: %d\n", ok);
    }
    return (ok == 1) ? 0 : 1;
}
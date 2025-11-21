#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./include/arvore_huffman.h"
#include "./include/auxiliar.h"
#include "./include/frequencia.h"

//compacta o arquivo de entrada e gera o arquivo .huff.
int compressor_comprimir_arquivo(const char* entrada, const char* saida) {
    //Calcular frequências
    FrequenciaCaracteres* freq = frequencia_criar();
    if (!freq) return -1;
    if (!frequencia_lerArquivo(freq, entrada)) {
        frequencia_destruir(freq);
        return -2;
    }
    const int* frequencias = frequencia_obter(freq);

    //Construir árvore de Huffman
    Node* raiz = arvorehuffman_construir(frequencias);
    if (!raiz) {
        frequencia_destruir(freq);
        return -3;
    }

    //Gera a tabela de códigos
    TabelaHuffman tabela = {0};
    arvorehuffman_gerar_tabela(raiz, &tabela);

    //Serializa a árvore
    unsigned char arv_serializada[4096]; // tamanho arbitrário, ajustar se necessário
    int tam_arv = arvorehuffman_serializar(raiz, arv_serializada, sizeof(arv_serializada));
    if (tam_arv <= 0) {
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -4;
    }

    //Abrir os arquivos
    FILE* fin = fopen(entrada, "rb");
    FILE* fout = fopen(saida, "wb");
    if (!fin || !fout) {
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -5;
    }

    //escrever a árvore serializada e tamanho do arquivo original
    fwrite(&tam_arv, sizeof(int), 1, fout);
    fwrite(arv_serializada, 1, tam_arv, fout);
    long tamanho_original = arquivo_obter_tamanho(entrada);
    fwrite(&tamanho_original, sizeof(long), 1, fout);

    //preparar o buffer e o escritor de bits
    unsigned char buffer[4096];
    EscritorBits* escritor = escritorbits_criar(buffer, sizeof(buffer));
    if (!escritor) {
        fclose(fin); fclose(fout);
        arvorehuffman_destruir(raiz);
        frequencia_destruir(freq);
        return -6;
    }

    //ler arquivo de entrada e escrever bits compactados
    int c;
    while ((c = fgetc(fin)) != EOF) {
        const char* codigo = (const char*)tabela.codigo[c];
        if (codigo) {
            escritorbits_escrever_codigo(escritor, codigo);
            // Se buffer cheio, escreve no arquivo
            if (escritor->byte_atual >= escritor->capacidade - 256) { // margem de segurança
                int bytes = escritorbits_finalizar(escritor);
                fwrite(buffer, 1, bytes, fout);
                escritor->byte_atual = 0;
                escritor->byte_accum = 0;
                escritor->bits_no_byte = 0;
            }
        }
    }
    //escrever bytes restantes
    int bytes_finais = escritorbits_finalizar(escritor);
    if (bytes_finais > 0) {
        fwrite(buffer, 1, bytes_finais, fout);
    }

    //Limpeza
    escritorbits_destruir(escritor);
    fclose(fin);
    fclose(fout);
    arvorehuffman_destruir(raiz);
    frequencia_destruir(freq);

    return 1;
}

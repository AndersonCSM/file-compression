#include "auxiliar.h"
#include "arvore_huffman.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// inicializar estrutura para escrita de bits em buffer.
EscritorBits *escritorbits_criar(unsigned char *buffer, int capacidade)
{
    EscritorBits *escritor = (EscritorBits *)malloc(sizeof(EscritorBits));
    if (escritor != NULL)
    {
        escritor->buffer = buffer;
        escritor->capacidade = capacidade;
        escritor->byte_atual = 0;
        escritor->byte_accum = 0;
        escritor->bits_no_byte = 0;
    }
    return escritor;
}

// acumular bits em byte completo.
void escritorbits_escrever_bit(EscritorBits *escritor, int bit)
{
    if (escritor->byte_atual >= escritor->capacidade)
        return; // Verifica se o escritor alcançou a capacidade máxima

    escritor->byte_accum |= (bit & 1) << escritor->bits_no_byte; // Operação or que adiciona o bit menos significativo realizando deslocamento
    escritor->bits_no_byte++;

    if (escritor->bits_no_byte == 8)
    {
        escritor->buffer[escritor->byte_atual++] = escritor->byte_accum;
        escritor->byte_accum = 0;
        escritor->bits_no_byte = 0;
    } // Quando tem 8 bits, completa o byte, escreve o byte e avança para proxima posição
}

// escrever sequência de bits do código.
void escritorbits_escrever_codigo(EscritorBits *escritor, const char *codigo)
{
    for (int i = 0; codigo[i] != '\0'; i++)
    {
        escritorbits_escrever_bit(escritor, codigo[i] - '0');
    }
}

// preenche último byte, retorna bytes escritos.
int escritorbits_finalizar(EscritorBits *escritor)
{
    // verifica se tem bits pendentes e escreve caso necessario
    if (escritor->bits_no_byte > 0)
    {
        escritor->buffer[escritor->byte_atual++] = escritor->byte_accum;
    }
    int bytes_escritos = escritor->byte_atual;
    escritor->byte_accum = 0;
    escritor->bits_no_byte = 0;
    return bytes_escritos; // Retorna o numero total de bytes escritos
}
void escritorbits_destruir(EscritorBits *escritor)
{
    free(escritor);
}

// inicializar para leitura sequencial de bits.
LeitorBits *leitorbits_criar(const unsigned char *buffer, int tamanho)
{

    // cria o leitor de bits para ser utilizados nas funções posteriores
    LeitorBits *leitor = (LeitorBits *)malloc(sizeof(LeitorBits));
    if (leitor != NULL)
    {
        leitor->buffer = buffer;
        leitor->tamanho = tamanho;
        leitor->byte_atual = 0;
        leitor->byte_atual_val = 0;
        leitor->bits_no_byte = 0;
    }

    return leitor;
}

// ler próximo bit procurando pelo próximo byte quando necessário.
int leitorbits_ler_bit(LeitorBits *leitor)
{
    if (leitorbits_eof(leitor))
        return -1;

    if (leitor->bits_no_byte == 0)
    {
        leitor->byte_atual_val = leitor->buffer[leitor->byte_atual++];
        leitor->bits_no_byte = 8;
    }

    int bit = (leitor->byte_atual_val >> (8 - leitor->bits_no_byte)) & 1;
    leitor->bits_no_byte--;
    return bit;
}

// Função para verificar se leu todos os bytes do buffer e todos os bits do ultimo byte
int leitorbits_eof(LeitorBits *leitor)
{

    return (leitor->byte_atual >= leitor->tamanho) && (leitor->bits_no_byte == 0);
}
void leitorbits_destruir(LeitorBits *leitor)
{
    free(leitor);
}

long arquivo_obter_tamanho(const char *nome_arquivo)
{
    FILE *arquivo = fopen(nome_arquivo, "rb");

    fseek(arquivo, 0, SEEK_END);   // vai até o final do arquivo
    long tamanho = ftell(arquivo); // obtém posição atual = tamanho
    fclose(arquivo);

    return tamanho;
}

// ler todo o arquivo
int arquivo_ler_tudo(const char *nome_arquivo, unsigned char *buffer, int maximo)
{
    FILE *arquivo = fopen(nome_arquivo, "rb");
    if (!arquivo)
        return -1;

    int lidos = fread(buffer, 1, maximo, arquivo);
    fclose(arquivo);

    return lidos;
}
void imprimir_hex(const char *rotulo, const unsigned char *buffer, int tamanho)
{
    printf("%s: ", rotulo);
    for (int i = 0; i < tamanho && i < 16; i++)
    {
        printf("%02X ", buffer[i]);
    }
    if (tamanho > 16)
        printf("...");
    printf("\n");
}
void imprimir_estatisticas(long original, long compactado)
{
    if (original == 0)
        return;
    double taxa = (1.0 - (double)compactado / original) * 100;
    printf("Original: %ld bytes\n", original);
    printf("Compactado: %ld bytes\n", compactado);
    printf("Taxa de compressão: %.2f%%\n", taxa);
}

// --- Implementação de Frequencia (Migrado de frequencia.c) ---

struct FrequenciaCaracteres
{
    int frequencias[ASCII_SIZE];
};

FrequenciaCaracteres *frequencia_criar()
{
    FrequenciaCaracteres *freq = (FrequenciaCaracteres *)malloc(sizeof(FrequenciaCaracteres));
    if (freq != NULL)
    {
        memset(freq->frequencias, 0, sizeof(freq->frequencias));
    }
    return freq;
}

void frequencia_destruir(FrequenciaCaracteres *freq)
{
    free(freq);
}

int frequencia_lerArquivo(FrequenciaCaracteres *freq, const char *nomeArquivo)
{
    if (freq == NULL || nomeArquivo == NULL)
    {
        return 0;
    }

    FILE *arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo %s\n", nomeArquivo);
        return 0;
    }

    int caractere; // Alterado de char para int
    while ((caractere = fgetc(arquivo)) != EOF)
    {
        freq->frequencias[(unsigned char)caractere]++;
    }

    fclose(arquivo);
    return 1;
}

const int *frequencia_obter(FrequenciaCaracteres *freq)
{
    if (freq == NULL)
    {
        return NULL;
    }
    return freq->frequencias;
}

void frequencia_imprimir(FrequenciaCaracteres *freq, const char *nomeArquivo)
{
    if (freq == NULL)
    {
        return;
    }

    printf("Frequencias dos caracteres no arquivo %s:\n", nomeArquivo);
    for (int i = 0; i < ASCII_SIZE; i++)
    {
        if (freq->frequencias[i] > 0)
        {
            printf("Caractere '%c' (ASCII %d): %d vezes\n", i, i, freq->frequencias[i]);
        }
    }
}

// --- Implementação de LerBit (Migrado de lerBit.c) ---

/**
 * Inicializa o buffer vazio
 */
void initBuffer(SimpleBitBuffer *b)
{
    b->buffer = 0;
    b->bufferSize = 0;
}
/**
 * Escreve em um buffer (tam = 1byte) o valor de um bit (0 ou 1)
 * Caso o byte esteja cheio, escreve (na tela) o valor do buffer, limpando-o em
 * seguida.
 */
void writeBuffer(SimpleBitBuffer *b, unsigned char bit)
{
    if (b->bufferSize == 8)
    {
        printf("%u\n", b->buffer);
        b->buffer = 0;
        b->bufferSize = 0;
    }
    b->buffer = (b->buffer << 1) | (bit & 0x1);
    b->bufferSize++;
}

/**
 * Permite que o byte seja escrito sem a necessidade do buffer esteja cheio.
 * Caso esteja incompleto, o valor do byte é completado com zeros à direita.
 */
void limparBuffer(SimpleBitBuffer *b)
{
    if (b->buffer > 0)
    {
        b->buffer = b->buffer << (8 - b->bufferSize);
        printf("%u\n", b->buffer);
        b->buffer = 0;
        b->bufferSize = 0;
    }
}

// --- Funções de Impressão da Árvore (Movidas de arvore_huffman.c) ---

// Função auxiliar de impressão (estática pois é usada apenas aqui)
static void imprimir_rec(Node *raiz, int nivel)
{
    if (raiz == NULL)
        return;

    imprimir_rec(raiz->dir, nivel + 1);

    for (int i = 0; i < nivel; i++)
        printf("   ");

    if (Node_folha(raiz))
    {
        printf("[%c:%d]\n", raiz->simbolo, raiz->freq);
    }
    else
    {
        printf("(*:%d)\n", raiz->freq);
    }

    imprimir_rec(raiz->esq, nivel + 1);
}

void arvorehuffman_imprimir(Node *raiz)
{
    printf("--- Arvore de Huffman ---\n");
    imprimir_rec(raiz, 0);
    printf("-------------------------\n");
}

// --- Funções de Salvar/Carregar Árvore em Arquivo .arv ---

/**
 * Salva a árvore de Huffman serializada em um arquivo .arv
 *
 * Formato do arquivo:
 * - 4 bytes: tamanho da árvore serializada (int)
 * - N bytes: árvore serializada
 *
 * @param nome_arquivo_arv Caminho do arquivo .arv a ser criado
 * @param raiz Raiz da árvore de Huffman
 * @return 1 se sucesso, 0 se erro
 */
int arvorehuffman_salvar_arquivo(const char *nome_arquivo_arv, Node *raiz)
{
    if (!nome_arquivo_arv || !raiz)
        return 0;

    // Buffer para serializar a árvore
    unsigned char arv_serializada[4096];
    int tam_arv = arvorehuffman_serializar(raiz, arv_serializada, sizeof(arv_serializada));

    if (tam_arv <= 0)
    {
        printf("Erro ao serializar a árvore\n");
        return 0;
    }

    // Abrir arquivo para escrita binária
    FILE *arquivo = fopen(nome_arquivo_arv, "wb");
    if (!arquivo)
    {
        printf("Erro ao criar o arquivo %s\n", nome_arquivo_arv);
        return 0;
    }

    // Escrever tamanho da árvore (4 bytes)
    fwrite(&tam_arv, sizeof(int), 1, arquivo);

    // Escrever árvore serializada
    fwrite(arv_serializada, 1, tam_arv, arquivo);

    fclose(arquivo);

    printf("Árvore de Huffman salva em: %s (%d bytes)\n", nome_arquivo_arv, tam_arv);
    return 1;
}

/**
 * Carrega a árvore de Huffman de um arquivo .arv
 */
Node *arvorehuffman_carregar_arquivo(const char *nome_arquivo_arv)
{
    if (!nome_arquivo_arv)
        return NULL;

    FILE *arquivo = fopen(nome_arquivo_arv, "rb");
    if (!arquivo)
    {
        printf("Erro ao abrir o arquivo %s\n", nome_arquivo_arv);
        return NULL;
    }

    // Ler tamanho da árvore (4 bytes)
    int tam_arv;
    if (fread(&tam_arv, sizeof(int), 1, arquivo) != 1)
    {
        printf("Erro ao ler tamanho da árvore\n");
        fclose(arquivo);
        return NULL;
    }

    // Validação de segurança
    if (tam_arv <= 0 || tam_arv > 4096)
    {
        printf("Tamanho de árvore inválido: %d\n", tam_arv);
        fclose(arquivo);
        return NULL;
    }

    // Ler árvore serializada
    unsigned char arv_serializada[4096];
    size_t lidos = fread(arv_serializada, 1, tam_arv, arquivo);
    fclose(arquivo);

    if (lidos != (size_t)tam_arv)
    {
        printf("Erro ao ler árvore serializada (esperado %d, lido %zu)\n", tam_arv, lidos);
        return NULL;
    }

    // CORREÇÃO: passa tam_arv (int), não &pos
    Node *raiz = arvorehuffman_desserializar(arv_serializada, tam_arv);

    if (!raiz)
    {
        printf("Erro ao deserializar a árvore\n");
        return NULL;
    }

    printf("Árvore de Huffman carregada de: %s\n", nome_arquivo_arv);
    return raiz;
}

/**
 * Função auxiliar recursiva para escrever a árvore no arquivo (versão simples)
 */
static void salvar_arvore_rec_simples(FILE *arquivo, Node *raiz, int nivel)
{
    if (raiz == NULL)
        return;

    // Imprime filho direito primeiro
    salvar_arvore_rec_simples(arquivo, raiz->dir, nivel + 1);

    // Indentação simples com espaços
    for (int i = 0; i < nivel; i++)
        fprintf(arquivo, "  ");

    // Mostra folha ou nó interno de forma simples
    if (Node_folha(raiz))
    {
        // Folha: mostra o caractere
        if (raiz->simbolo >= 32 && raiz->simbolo <= 126)
        {
            fprintf(arquivo, "'%c' (%d vezes)\n", raiz->simbolo, raiz->freq);
        }
        else
        {
            fprintf(arquivo, "[%d] (%d vezes)\n", raiz->simbolo, raiz->freq);
        }
    }
    else
    {
        // Nó interno
        fprintf(arquivo, "* (%d)\n", raiz->freq);
    }

    // Imprime filho esquerdo
    salvar_arvore_rec_simples(arquivo, raiz->esq, nivel + 1);
}

/**
 * Salva a árvore de Huffman em formato texto SIMPLES (.txt)
 */
int arvorehuffman_salvar_txt(const char *nome_arquivo_txt, Node *raiz)
{
    if (!nome_arquivo_txt || !raiz)
        return 0;

    FILE *arquivo = fopen(nome_arquivo_txt, "w");
    if (!arquivo)
    {
        printf("Erro ao criar o arquivo %s\n", nome_arquivo_txt);
        return 0;
    }

    // Cabeçalho simples
    fprintf(arquivo, "ARVORE DE HUFFMAN\n");
    fprintf(arquivo, "=================\n\n");
    fprintf(arquivo, "Como ler:\n");
    fprintf(arquivo, "  * = no interno (soma das frequencias)\n");
    fprintf(arquivo, "  'x' = caractere (folha da arvore)\n");
    fprintf(arquivo, "  Indentacao = nivel na arvore\n\n");
    fprintf(arquivo, "-----------------\n");
    fprintf(arquivo, "ESTRUTURA:\n");
    fprintf(arquivo, "-----------------\n");

    // Escreve a árvore de forma simples
    salvar_arvore_rec_simples(arquivo, raiz, 0);

    // Tabela de códigos simplificada
    fprintf(arquivo, "\n-----------------\n");
    fprintf(arquivo, "CODIGOS:\n");
    fprintf(arquivo, "-----------------\n");

    // Gera a tabela de códigos
    TabelaHuffman tabela = {0};
    arvorehuffman_gerar_tabela(raiz, &tabela);

    // Imprime apenas os códigos que existem
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i] != NULL)
        {
            if (i >= 32 && i <= 126) // Caractere imprimível
            {
                fprintf(arquivo, "'%c' = %s\n", i, tabela.codigo[i]);
            }
            else if (i == 10) // Nova linha
            {
                fprintf(arquivo, "\\n = %s\n", tabela.codigo[i]);
            }
            else if (i == 13) // Retorno de carro
            {
                fprintf(arquivo, "\\r = %s\n", tabela.codigo[i]);
            }
            else if (i == 9) // Tab
            {
                fprintf(arquivo, "\\t = %s\n", tabela.codigo[i]);
            }
            else if (i == 32) // Espaço
            {
                fprintf(arquivo, "' ' = %s\n", tabela.codigo[i]);
            }
            else // Outros caracteres de controle
            {
                fprintf(arquivo, "[%d] = %s\n", i, tabela.codigo[i]);
            }
        }
    }

    fprintf(arquivo, "\n-----------------\n");
    fprintf(arquivo, "FIM\n");

    // Libera memória da tabela
    for (int i = 0; i < 256; i++)
    {
        if (tabela.codigo[i])
            free(tabela.codigo[i]);
    }

    fclose(arquivo);
    printf("Arvore salva em: %s\n", nome_arquivo_txt);
    return 1;
}

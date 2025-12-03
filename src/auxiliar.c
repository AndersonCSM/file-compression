#include "../include/auxiliar.h"
#include "../include/arvore_huffman.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Cria e inicializa uma estrutura para escrita de bits em buffer.
EscritorBits *escritorbits_criar(unsigned char *buffer, int capacidade)
{
    /*
    Permite escrever bits individuais em um buffer de bytes.
    Acumula até 8 bits para formar um byte completo antes de gravar.
    */

    EscritorBits *escritor = (EscritorBits *)malloc(sizeof(EscritorBits));
    if (escritor != NULL)
    {
        escritor->buffer = buffer;         // Buffer destino
        escritor->capacidade = capacidade; // limite do buffer
        escritor->byte_atual = 0;          // começa no indice 0
        escritor->byte_accum = 0;          // acumulador inicia vazio 0000_0000
        escritor->bits_no_byte = 0;        // ainda não acumulou nenhum bit = 0
    }
    return escritor;
}

// acumular bits em byte completo.
void escritorbits_escrever_bit(EscritorBits *escritor, int bit)
{
    /**
    Escreve um único bit (0 ou 1) no buffer
    Acumula bits até formar um byte completo (8 bits), então grava no buffer

    Exemplo: escrever "101" resulta em:
    - 1º bit: byte_accum = 00000001, bits_no_byte = 1
    - 2º bit: byte_accum = 00000001, bits_no_byte = 2 (bit 0)
    - 3º bit: byte_accum = 00000101, bits_no_byte = 3
     */

    // Verifica overflow: se já encheu o buffer, não escreve mais
    if (escritor->byte_atual >= escritor->capacidade)
        return; // Verifica se o escritor alcançou a capacidade máxima

    // Operação bit a bit: adiciona o novo bit na posição correta
    // operação de bits: (bit & 1) garante que seja 0 ou 1 - operação test
    // shift a esquerda: << bits_no_byte desloca para a posição correta
    // operação de bits: |= faz OR com o acumulador (adiciona o bit sem perder os anteriores) - operacao enable/set
    escritor->byte_accum |= (bit & 1) << escritor->bits_no_byte; // Operação or que adiciona o bit menos significativo realizando deslocamento
    escritor->bits_no_byte++;

    // Quando completa 8 bits(1x byte), grava o byte no buffer
    if (escritor->bits_no_byte == 8)
    {
        // grava o byte no buffer na posição byte_atual, pós-incrementa(++) a posição
        escritor->buffer[escritor->byte_atual++] = escritor->byte_accum;
        escritor->byte_accum = 0;   // reseta o acumulador pro pŕoximo byte
        escritor->bits_no_byte = 0; // reseta o contador pro próximo byte
    } // Quando tem 8 bits, completa o byte, escreve o byte e avança para proxima posição
}

// escreve sequência de bits do código.
/*
Escreve uma sequência de bits (string de '0' e '1')
Exemplo: "1011" escreve 4 bits individualmente
*/
void escritorbits_escrever_codigo(EscritorBits *escritor, const char *codigo)
{
    for (int i = 0; codigo[i] != '\0'; i++)
    {
        // Converte '0' -> 0 e '1' -> 1 subtraindo ASCII de '0'
        escritorbits_escrever_bit(escritor, codigo[i] - '0');
    }
}

// preenche último byte, retorna bytes escritos.
/*
Finaliza a escrita, gravando bits pendentes (último byte incompleto)
Se houver bits no acumulador (1-7 bits), preenche com zeros à esquerda

Exemplo: se bits_no_byte = 3 e byte_accum = 00000101
- grava 00000101 (os 5 bits restantes ficam como 0)
*/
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

// libera da memória o escritor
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
        leitor->buffer = buffer;    // buffer de entrada
        leitor->tamanho = tamanho;  // tamanho do buffer
        leitor->byte_atual = 0;     // inicio no byte 0
        leitor->byte_atual_val = 0; // nenhum byte carregado
        leitor->bits_no_byte = 0;   // nenhum bit disponível
    }

    return leitor;
}

// ler próximo bit procurando pelo próximo byte quando necessário.
int leitorbits_ler_bit(LeitorBits *leitor)
{
    /*
    Lê o próximo bit do buffer usando LSB-first (da DIREITA para ESQUERDA)
    Quando acaba os bits do byte atual, carrega o próximo byte.

    Exemplo: buffer[0] = 00000101 (escrito com "101" LSB-first)
    - 1ª leitura: retorna 1 (bit 0 - LSB, mais à direita)
    - 2ª leitura: retorna 0 (bit 1)
    - 3ª leitura: retorna 1 (bit 2)
    - 4ª leitura: retorna 0 (bit 3 - padding)
    ...
    */
    if (leitorbits_eof(leitor)) // Verifica se já leu todo o buffer
        return -1;              // Retorna -1 para indicar fim do arquivo (EOF)

    // Se não há bits disponíveis no byte atual, carrega o próximo
    if (leitor->bits_no_byte == 0)
    {
        leitor->byte_atual_val = leitor->buffer[leitor->byte_atual++]; // proximo byte
        leitor->bits_no_byte = 8;                                      // Agora tem 8 bits disponíveis para ler
    }

    /*
     * Extrai o próximo bit usando LSB-first (direita → esquerda)
     *
     * Fórmula: bits_lidos = 8 - bits_no_byte
     * - Indica quantos bits já foram lidos deste byte (0 a 7)
     *
     * Deslocamento: byte >> bits_lidos
     * - Move o bit desejado para a posição 0 (mais à direita)
     *
     * Máscara: & 1
     * - Pega apenas o bit na posição 0, descartando os demais
     *
     * Exemplo detalhado com byte_atual_val = 00000101:
     *
     * 1ª leitura (bits_no_byte = 8):
     *   bits_lidos = 8 - 8 = 0
     *   00000101 >> 0 = 00000101
     *   00000101 & 1 = 1 ✓ (bit posição 0)
     *
     * 2ª leitura (bits_no_byte = 7):
     *   bits_lidos = 8 - 7 = 1
     *   00000101 >> 1 = 00000010
     *   00000010 & 1 = 0 ✓ (bit posição 1)
     *
     * 3ª leitura (bits_no_byte = 6):
     *   bits_lidos = 8 - 6 = 2
     *   00000101 >> 2 = 00000001
     *   00000001 & 1 = 1 ✓ (bit posição 2)
     */
    int bits_lidos = 8 - leitor->bits_no_byte;            // Quantos bits já foram lidos
    int bit = (leitor->byte_atual_val >> bits_lidos) & 1; // Extrai o bit na posição correta
    leitor->bits_no_byte--;                               // decrementa a qtd de bits
    return bit;
}

// Função para verificar se leu todos os bytes do buffer e todos os bits do ultimo byte
int leitorbits_eof(LeitorBits *leitor)
{

    return (leitor->byte_atual >= leitor->tamanho) && (leitor->bits_no_byte == 0);
}

// libera da memória a estruturaa de ler bits
void leitorbits_destruir(LeitorBits *leitor)
{
    free(leitor);
}

// obtem o tamnho do arquivo
long arquivo_obter_tamanho(const char *nome_arquivo)
{
    /*
     * 1. Abre o arquivo em modo binário ("rb")
     * 2. Move o cursor para o final (SEEK_END)
     * 3. Obtém a posição do cursor = tamanho total
     * 4. Fecha o arquivo
     */

    FILE *arquivo = fopen(nome_arquivo, "rb");

    fseek(arquivo, 0, SEEK_END);   // vai até o final do arquivo
    long tamanho = ftell(arquivo); // obtém posição atual = tamanho
    fclose(arquivo);

    return tamanho;
}

// ler todo o arquivo
int arquivo_ler_tudo(const char *nome_arquivo, unsigned char *buffer, int maximo)
{
    // Lê todo o conteúdo de um arquivo para um buffer.
    FILE *arquivo = fopen(nome_arquivo, "rb");
    if (!arquivo)
        return -1;

    // fread retorna quantos bytes foram lidos
    int lidos = fread(buffer, 1, maximo, arquivo);
    fclose(arquivo);

    return lidos;
}

// Imprime os primeiros bytes de um buffer em formato hexadecimal.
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
    /*
     * Imprime estatísticas de compressão.
     * Calcula e exibe a taxa de redução de tamanho.
     *
     * Exemplo de saída:
     * Original: 1000 bytes
     * Compactado: 450 bytes
     * Taxa de compressão: 55.00%
     */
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

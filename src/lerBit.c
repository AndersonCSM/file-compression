#include <stdio.h>
#include <stdlib.h>

/**
 * Constroi uma estrutura simples do buffer.
 */
typedef struct {
  unsigned char buffer; //[0 - 255]
  unsigned bufferSize;  //==8 Escrever
} buffer;

/**
 * Inicializa o buffer vazio
 */
void initBuffer(buffer *b) {
  b->buffer = 0;
  b->bufferSize = 0;
}
/**
 * Escreve em um buffer (tam = 1byte) o valor de um bit (0 ou 1)
 * Caso o byte esteja cheio, escreve (na tela) o valor do buffer, limpando-o em
 * seguida.
 */
void writeBuffer(buffer *b, unsigned char bit) {
  if (b->bufferSize == 8) {
    printf("%u\n", b->buffer);
    b->buffer = 0;
    b->bufferSize = 0;
  }
  b->buffer = (b->buffer << 1) | bit & 0x1;
  b->bufferSize++;
}

/**
 * Permite que o byte seja escrito sem a necessidade do buffer esteja cheio.
 * Caso esteja incompleto, o valor do byte é completado com zeros à direita.
 */
void limparBuffer(buffer *b) {
  if (b->buffer > 0) {
    b->buffer = b->buffer << (8 - b->bufferSize);
    printf("%u\n", b->buffer);
    b->buffer = 0;
    b->bufferSize = 0;
  }
}
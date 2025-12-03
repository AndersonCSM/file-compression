#
# Makefile (Hybrid: Windows & Linux)

# Este arquivo gerencia todo o processo de compilação do projeto.
# Detecta automaticamente o SO para ajustar comandos de pasta e execução.
#

CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include


# Detecção de Sistema Operacional e Comandos Específicos

ifeq ($(OS),Windows_NT)
    # Configurações Windows
    FIXPATH = $(subst /,\,$1)
    MKDIR = if not exist "$(call FIXPATH,$1)" mkdir "$(call FIXPATH,$1)"
    RM = if exist "$(call FIXPATH,$1)" rmdir /s /q "$(call FIXPATH,$1)"
    RUN_CMD = "$(call FIXPATH,$1)"
    EXT = .exe
else
    # Configurações Linux/Unix
    FIXPATH = $1
    MKDIR = mkdir -p "$1"
    RM = rm -rf "$1"
    RUN_CMD = ./$1
    EXT = 
endif





# Makefile para entrega: compila compressao.c e descompressao.c separadamente


CC = gcc
CFLAGS = -Wall -Wextra -O2


compressao:
	$(CC) $(CFLAGS) compressao.c arvore_huffman.c auxiliar.c -o main

descompressao:
	$(CC) $(CFLAGS) descompressao.c arvore_huffman.c auxiliar.c -o main

clean:
	rm -f main

.PHONY: compressao descompressao clean
#
# Makefile (Hybrid: Windows & Linux)
# ------------------------------------------------------------
# Este arquivo gerencia todo o processo de compilação do projeto.
# Detecta automaticamente o SO para ajustar comandos de pasta e execução.
#

CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include

# ------------------------------------------------------------
# Detecção de Sistema Operacional e Comandos Específicos
# ------------------------------------------------------------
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

# ------------------------------------------------------------

# Diretórios e Alvos (ajustado para não usar subpastas nem arquivos de teste)
# ------------------------------------------------------------
BIN_DIR = bin
TARGET = $(BIN_DIR)/huffman$(EXT)
LIB_SRCS = compressor.c descompressor.c arvore_huffman.c auxiliar.c 
LIB_OBJS = $(patsubst %.c, $(BIN_DIR)/%.o, $(LIB_SRCS))

# ------------------------------------------------------------
# Regras de Compilação
# ------------------------------------------------------------

all: $(TARGET)

$(BIN_DIR):
	@$(call MKDIR,$(BIN_DIR))

$(TARGET): main.c $(LIB_SRCS) | $(BIN_DIR)
	$(CC) $(CFLAGS) main.c $(LIB_SRCS) -o $(TARGET)

# Limpeza dos arquivos gerados
clean:
	@$(call RM,$(BIN_DIR))

# ------------------------------------------------------------
# Regras de Execução
# ------------------------------------------------------------

# Exemplo de uso: make run ARGS="c animacao.tex animacao.huff"
run: $(TARGET)
	@$(call RUN_CMD,$(TARGET)) $(ARGS)

.PHONY: all clean run
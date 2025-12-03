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
# Diretórios e Alvos
# ------------------------------------------------------------
OUTPUT_DIR = output
OBJ_DIR = $(OUTPUT_DIR)/obj
BIN_DIR = $(OUTPUT_DIR)/bin
FILES_DIR = $(OUTPUT_DIR)/files

# Alvo final (Executável principal)
TARGET = $(BIN_DIR)/huffman$(EXT)

# Fontes da Biblioteca (Core)
LIB_SRCS = src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c
LIB_OBJS = $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(LIB_SRCS))

# Testes (Binários)
TEST1 = $(BIN_DIR)/test1$(EXT)
TEST2 = $(BIN_DIR)/test2$(EXT)
TEST3 = $(BIN_DIR)/test3$(EXT)
TEST5 = $(BIN_DIR)/test5$(EXT)

# ------------------------------------------------------------
# Regras de Compilação
# ------------------------------------------------------------

all: $(TARGET) $(TEST1) $(TEST2) $(TEST3) $(TEST5)

# Compilação do Executável Principal (antigo main.c, agora test4.c)
$(TARGET): tests/test4.c $(LIB_OBJS)
	@$(call MKDIR,$(BIN_DIR))
	@$(call MKDIR,$(FILES_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $(TARGET)

# Compilação dos Testes
$(TEST1): tests/test1.c $(LIB_OBJS)
	@$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST2): tests/test2.c $(LIB_OBJS)
	@$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST3): tests/test3.c $(LIB_OBJS)
	@$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST5): tests/test5.c $(LIB_OBJS)
	@$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

# Regra genérica para objetos da biblioteca
$(OBJ_DIR)/%.o: src/%.c
	@$(call MKDIR,$(OBJ_DIR))
	@$(call MKDIR,$(FILES_DIR))
	$(CC) $(CFLAGS) -c $< -o $@

# Limpeza dos arquivos gerados
clean:
	@$(call RM,$(OUTPUT_DIR))
	@$(call RM,bin)

# ------------------------------------------------------------
# Regras de Execução
# ------------------------------------------------------------

# Exemplo de uso: make run ARGS="c data/animacao.tex data/animacao.huff"
run: $(TARGET)
	@$(call RUN_CMD,$(TARGET)) $(ARGS)

run-test1: $(TEST1)
	@$(call MKDIR,$(FILES_DIR))
	@echo [Executando Teste 1]
	@$(call RUN_CMD,$(TEST1))

run-test2: $(TEST2)
	@$(call MKDIR,$(FILES_DIR))
	@echo [Executando Teste 2]
	@$(call RUN_CMD,$(TEST2))

run-test3: $(TEST3)
	@echo [Executando Teste 3]
	@$(call RUN_CMD,$(TEST3))

run-test5: $(TEST5)
	@echo [Executando Teste 5]
	@$(call RUN_CMD,$(TEST5))

.PHONY: all clean run run-test1 run-test2 run-test3 run-test5
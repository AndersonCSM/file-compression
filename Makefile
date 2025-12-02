#
# Makefile 
# ------------------------------------------------------------
# Este arquivo gerencia todo o processo de compilação do projeto.
# Ele define as regras para criar pastas automaticamente,
# compilar a biblioteca central (core), gerar o executável principal e
# construir os binários de teste unitário.
#

# Configurações do compilador e flags
# Define o GCC, habilita todos os warnings (-Wall -Wextra), otimização (-O2)
# e inclui o diretório de cabeçalhos locais (-I)
#

CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include

# Diretórios
## Diretório de saída para objetos, binários e arquivos
OUTPUT_DIR = output
OBJ_DIR = $(OUTPUT_DIR)/obj
BIN_DIR = $(OUTPUT_DIR)/bin
FILES_DIR = $(OUTPUT_DIR)/files

# Alvo final
## Executável principal
TARGET = $(BIN_DIR)/huffman

# Fontes da Biblioteca (Core)
## Lista de arquivos fonte da biblioteca
LIB_SRCS = src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c
LIB_OBJS = $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(LIB_SRCS))

# Testes
## Binários de teste unitário
TEST1 = $(BIN_DIR)/test1
TEST2 = $(BIN_DIR)/test2
TEST3 = $(BIN_DIR)/test3
TEST5 = $(BIN_DIR)/test5

## Regras de Compilação
all: $(TARGET) $(TEST1) $(TEST2) $(TEST3) $(TEST5)


# Detecta o sistema operacional
ifeq ($(OS),Windows_NT)
    MKDIR = if not exist "$(subst /,\\,$(1))" mkdir "$(subst /,\\,$(1))"
    RMDIR = if exist "$(subst /,\\,$(1))" rmdir /s /q "$(subst /,\\,$(1))"
    SEP = \\
else
    MKDIR = mkdir -p $(1)
    RMDIR = rm -rf $(1)
    SEP = /
endif

# Compilação do Executável Principal (antigo main.c, agora test4.c)
## Usa o test4.c como ponto de entrada principal
$(TARGET): tests/test4.c $(LIB_OBJS)
	$(call MKDIR,$(BIN_DIR))
	$(call MKDIR,$(FILES_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $(TARGET)


# Compilação dos Testes
## Cada teste é compilado com os objetos da biblioteca
$(TEST1): tests/test1.c $(LIB_OBJS)
	$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST2): tests/test2.c $(LIB_OBJS)
	$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST3): tests/test3.c $(LIB_OBJS)
	$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST5): tests/test5.c $(LIB_OBJS)
	$(call MKDIR,$(BIN_DIR))
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@


# Regra genérica para objetos da biblioteca
## Compila cada arquivo fonte da biblioteca em um objeto
$(OBJ_DIR)/%.o: src/%.c
	$(call MKDIR,$(OBJ_DIR))
	$(call MKDIR,$(FILES_DIR))
	$(CC) $(CFLAGS) -c $< -o $@


# Limpeza dos arquivos gerados
clean:
	$(call RMDIR,$(OUTPUT_DIR))
	$(call RMDIR,bin)


# Exemplo de uso 1: "make run ARGS="c data/animacao.tex data/animacao.huff"
# Exemplo de uso 2: "make run ARGS="d data/animacao.huff data/animacao_recuperado.tex"
## Regra para rodar o executável principal com argumentos
run: $(TARGET)
	@$(TARGET) $(ARGS)


# Regras para rodar os testes
## Cada teste cria a pasta de arquivos se não existir e executa o binário correspondente
run-test1: $(TEST1)
	$(call MKDIR,$(FILES_DIR))
	@echo [Executando Teste 1]
	@$(TEST1)

run-test2: $(TEST2)
	$(call MKDIR,$(FILES_DIR))
	@echo [Executando Teste 2]
	@$(TEST2)

run-test3: $(TEST3)
	@echo [Executando Teste 3]
	@$(TEST3)

run-test5: $(TEST5)
	@echo [Executando Teste 5]
	@$(TEST5)

.PHONY: all clean run run-test1 run-test2 run-test3 run-test5
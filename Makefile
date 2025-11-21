CC = gcc
CFLAGS = -Wall -Wextra -O2 -I./include

# Diretórios
OUTPUT_DIR = output
OBJ_DIR = $(OUTPUT_DIR)/obj
BIN_DIR = $(OUTPUT_DIR)/bin

# Alvo final
TARGET = $(BIN_DIR)/huffman

# Fontes da Biblioteca (Core)
LIB_SRCS = src/compressor.c src/descompressor.c src/arvore_huffman.c src/auxiliar.c
LIB_OBJS = $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(LIB_SRCS))

# Testes
TEST1 = $(BIN_DIR)/test1
TEST2 = $(BIN_DIR)/test2
TEST3 = $(BIN_DIR)/test3
TEST5 = $(BIN_DIR)/test5

all: $(TARGET) $(TEST1) $(TEST2) $(TEST3) $(TEST5)

# Compilação do Executável Principal (antigo main.c, agora test4.c)
$(TARGET): tests/test4.c $(LIB_OBJS)
	@if not exist "$(subst /,\,$(BIN_DIR))" mkdir "$(subst /,\,$(BIN_DIR))"
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $(TARGET)

# Compilação dos Testes
$(TEST1): tests/test1.c $(LIB_OBJS)
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST2): tests/test2.c $(LIB_OBJS)
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST3): tests/test3.c $(LIB_OBJS)
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

$(TEST5): tests/test5.c $(LIB_OBJS)
	$(CC) $(CFLAGS) $< $(LIB_OBJS) -o $@

# Regra genérica para objetos da biblioteca
$(OBJ_DIR)/%.o: src/%.c
	@if not exist "$(subst /,\,$(OBJ_DIR))" mkdir "$(subst /,\,$(OBJ_DIR))"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	@if exist "$(subst /,\,$(OUTPUT_DIR))" rmdir /s /q "$(subst /,\,$(OUTPUT_DIR))"
	@if exist bin rmdir /s /q bin

# Exemplo de uso: make run ARGS="c data/animacao.tex data/animacao.huff"
run: $(TARGET)
	@$(subst /,\,$(TARGET)) $(ARGS)

.PHONY: all clean run
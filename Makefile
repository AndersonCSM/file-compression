CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = lerArquivos
OBJS = lerArquivos.o frequencia.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
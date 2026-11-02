CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
SRCS = src/main.c src/automato_utils.c src/parte1_io_teste.c src/parte2_afn_lambda.c src/parte3_afd_min.c src/parte4_operacoes.c
TARGET = lfa

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o

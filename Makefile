CC = clang
CFLAGS = -Wall -Werror -Wextra -Wpedantic -g

all: encode decode

encode: encode.o trie.o word.o io.o bits.o
	$(CC) -o encode encode.o trie.o word.o io.o bits.o

decode: decode.o trie.o word.o io.o bits.o
	$(CC) -o decode decode.o trie.o word.o io.o bits.o

encode.o: encode.c
	$(CC) $(CFLAGS) -c encode.c

decode.o: decode.c
	$(CC) $(CFLAGS) -c decode.c

trie.o: trie.c
	$(CC) $(CFLAGS) -c trie.c

word.o: word.c
	$(CC) $(CFLAGS) -c word.c

io.o: io.c
	$(CC) $(CFLAGS) -c io.c

bits.o: bits.c
	$(CC) $(CFLAGS) -c bits.c

clean:
	rm -f encode decode *.o

format:
	clang-format -i -style=file *.[ch]
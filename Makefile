CC = gcc

CFLAGS = -Wall -Wextra

LIBS = -lcurl -lcjson

FILES = main.c mistral.c http_client.c

all:
	$(CC) $(CFLAGS) $(FILES) -o terminal-ai $(LIBS)

clean:
	rm -f terminal-ai

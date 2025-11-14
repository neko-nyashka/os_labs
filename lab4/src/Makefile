CC = gcc 

all: server client test

server:
	$(CC) -c server.c
	$(CC) server.o -o server
client:
	$(CC) -c client.c
	$(CC) client.o -o client

server.o: server.c
	$(CC) -c server.c

client.o: client.c
	$(CC) -c client.c

test:
	@./server &
	@sleep 2
	@./client
	@sleep 1
docker_test:
	docker build -t app .
	docker run --rm -it app

clean:
	rm -rf server client *.o
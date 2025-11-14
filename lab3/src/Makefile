CC = gcc 
OBJDIR = output

CLIENT = client
SERVER = server

all: $(CLIENT) $(SERVER)

$(CLIENT): client.c structs.h
	@mkdir -p $(OBJDIR)
	$(CC)  -o $(OBJDIR)/$(CLIENT) client.c

$(SERVER): server.c structs.h
	@mkdir -p $(OBJDIR)
	$(CC)  -o $(OBJDIR)/$(SERVER) server.c

run_docker:
	docker build -t os .
	docker run --rm -it os

clean:
	rm -rf $(OBJDIR)

/*Сервер. Создать гнездо без установления соединения домена INET.
Присвоить ему имя. При поступлении клиентского сообщения определить системную 
составляющую приоритета  полученных процессов и переслать клиенту.*/



#include <sys/socket.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr)); 
    addr.sin_family = AF_INET;
    addr.sin_port = 7000;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");   


    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    bind(sockfd, (const struct sockaddr *)&addr, sizeof(addr));
    printf("Server listening on port 7000...\n");



    char buffer[2048];
    struct sockaddr_in client_addr;
    socklen_t addrlen = sizeof(client_addr);
    ssize_t recv_len = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&client_addr, &addrlen);
    
    printf("Server received message from client:\n%s\n", buffer);
    char command[8192] = "ps -p ";
    char *pid_str = strtok(buffer, "\n");
    int first = 1;
    
    while (pid_str != NULL) {
        if (!first) {
            strcat(command, " -p ");
        }
        strcat(command, pid_str);
        first = 0;
        
        pid_str = strtok(NULL, "\n");
    }

    strcat(command, " -o pid,ni");
    char line[256];
    int size = 0;
    char response[2048] = {0}; 
    FILE *fp = popen(command, "r");
    while (fgets(line, sizeof(line), fp) != NULL) {
       int len = strlen(line);
        if (size + len < 2048) { 
            strcpy(response + size, line);
            size += len;
        } 

    }
    
    
    sendto(sockfd, response, sizeof(response), 0,(struct sockaddr*)&client_addr, addrlen);
    printf("Server sent response to client:\n%s\n", response);

    close(sockfd);
    return 0;
}
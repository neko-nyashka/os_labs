/*
Клиент. Создать гнездо без установления соединения домена INET.
Определить идентификаторы процессов, являющихся системными и переслать эти данные в серверное гнездо.
При получении ответа от сервера, распечатать поступившую информацию.

*/

#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h> 
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
 struct sockaddr_in server_addr;
    
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = 7000;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); 

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    char data[2048] = {0};
    char *command = "pgrep -u 0";
    FILE *fp = popen(command, "r");
    char line[10];
    int size = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        int len = strlen(line);
        if (size + len < 2048) { 
            strcpy(data + size, line);
            size += len;
        } 
    }
    
    pclose(fp);

    printf("Client sending to server...\n%s\n", data);
    sendto(sockfd, data, strlen(data) + 1, 0,(struct sockaddr*)&server_addr, sizeof(server_addr));

    socklen_t addrlen = sizeof(server_addr);
    char buffer[2048];
    recvfrom(sockfd, buffer, sizeof(buffer), 0,(struct sockaddr*)&server_addr, &addrlen);

    printf("Client received from server:\n%s\n", buffer);

    close(sockfd);


    return 0;
}
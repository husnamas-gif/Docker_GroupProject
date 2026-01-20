#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 5002

int main() {
    int sock;
    struct sockaddr_in server;
    struct hostent *host;
    char message[] = "GET";
    char buffer[1024] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    host = gethostbyname("c-server");
    if (host == NULL) {
        perror("gethostbyname failed");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    memcpy(&server.sin_addr, host->h_addr, host->h_length);

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    send(sock, message, strlen(message), 0);
    recv(sock, buffer, sizeof(buffer), 0);

    printf("Latest points from C server: %s\n", buffer);

    close(sock);
    return 0;
}

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int clientSocket;
    struct sockaddr_in server;
    char ip[100], result[1000];

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (struct sockaddr *)&server, sizeof(server));

    printf("Enter IP address: ");
    fgets(ip, sizeof(ip), stdin);

    ip[strcspn(ip, "\n")] = '\0';

    send(clientSocket, ip, strlen(ip) + 1, 0);

    recv(clientSocket, result, sizeof(result) - 1, 0);

    printf("%s\n", result);

    close(clientSocket);

    return 0;
}

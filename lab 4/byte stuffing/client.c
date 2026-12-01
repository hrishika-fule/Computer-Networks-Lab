#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int clientSocket;
    struct sockaddr_in serverAddress;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }
    else
        printf("Socket created successfully\n");

    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9000);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    int constatus = connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
    if (constatus == -1)
    {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }
    else
        printf("Connection established.\n");

    char data[100], stuffed[200];
    int j = 0;

    printf("Enter data: ");
    scanf("%s", data);

    // Start FLAG
    stuffed[j++] = '$';

    for (int i = 0; data[i] != '\0'; i++) {

        if (data[i] == '$' || data[i] == '/')
            stuffed[j++] = '/';

        stuffed[j++] = data[i];
    }

    // End FLAG
    stuffed[j++] = '$';
    stuffed[j] = '\0';

    printf("Stuffed data: %s\n", stuffed);

    send(clientSocket, stuffed, strlen(stuffed) + 1, 0);

    close(clientSocket);

    return 0;
}


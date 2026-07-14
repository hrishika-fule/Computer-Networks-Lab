#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int serverSocket;
    char buffer[256];
    char serverMessage[] = "Hello Client, UDP connection successful";

    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientLen = sizeof(clientAddress);

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket < 0) {
        printf("Socket creation failed\\n");
        return 1;
    }

    // Server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9001);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(serverSocket,
             (struct sockaddr *)&serverAddress,
             sizeof(serverAddress)) < 0) {
        printf("Binding failed\\n");
        return 1;
    }

    printf("UDP Server is waiting for client...\\n");

    // Receive message from client
    recvfrom(serverSocket,
             buffer,
             sizeof(buffer),
             0,
             (struct sockaddr *)&clientAddress,
             &clientLen);

    printf("Message from client: %s\\n", buffer);

    // Send reply to client
    sendto(serverSocket,
           serverMessage,
           sizeof(serverMessage),
           0,
           (struct sockaddr *)&clientAddress,
           clientLen);

    printf("Reply sent to client\\n");

    close(serverSocket);
    return 0;
}

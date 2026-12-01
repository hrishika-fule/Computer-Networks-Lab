#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int clientSocket;
    char clientMessage[] = "Hello Server";
    char serverReply[256];

    struct sockaddr_in serverAddress;
    socklen_t addrLen = sizeof(serverAddress);

    // Create UDP socket
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket < 0) {
        printf("Socket creation failed\\n");
        return 1;
    }

    // Server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(9001);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message to server
    sendto(clientSocket,
           clientMessage,
           sizeof(clientMessage),
           0,
           (struct sockaddr *)&serverAddress,
           addrLen);

    // Receive reply from server
    recvfrom(clientSocket,
             serverReply,
             sizeof(serverReply),
             0,
             NULL,
             NULL);

    printf("Reply from server: %s\\n", serverReply);

    close(clientSocket);
    return 0;
}

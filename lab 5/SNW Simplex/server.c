#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server, client;
    struct sockaddr_in address;

    char frame;
    char data[100];
    int count = 0;

    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("Socket failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(9000);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server);
        return 1;
    }

    listen(server, 3);

    printf("Waiting for client...\n");

    client = accept(server, NULL, NULL);

    if (client < 0) {
        perror("Accept failed");
        close(server);
        return 1;
    }

    printf("Client connected.\n");

    while (count < 99) {

        int n = recv(client, &frame, 1, MSG_WAITALL);

        if (n <= 0)
            break;

        data[count++] = frame;

        printf("Received frame: %c\n", frame);

        if (send(client, "ACK", 3, 0) != 3)
            break;

        printf("Acknowledgment sent.\n");
    }

    data[count] = '\0';

    printf("\nOriginal data received: %s\n", data);

    close(client);
    close(server);

    return 0;
}


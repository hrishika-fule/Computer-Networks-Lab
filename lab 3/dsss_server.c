#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define N 11

int main()
{
    int server, client;
    struct sockaddr_in address;

    char pn[] = "10110111000";
    char packet[N];
    char decoded[100];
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

    if (listen(server, 3) < 0) {
        perror("Listen failed");
        close(server);
        return 1;
    }

    printf("Waiting for client...\n");

    client = accept(server, NULL, NULL);

    if (client < 0) {
        perror("Accept failed");
        close(server);
        return 1;
    }

    printf("Client connected.\n");

    while (count < 99) {

        int received = recv(client, packet, N, MSG_WAITALL);

        if (received < N)
            break;

        int zeros = 0, ones = 0;

        printf("Received: %.*s\n", N, packet);

        // XOR received packet with PN sequence
        for (int j = 0; j < N; j++) {
            int bit = (packet[j] - '0') ^ (pn[j] - '0');

            if (bit == 0)
                zeros++;
            else
                ones++;
        }

        // Find the original data bit
        if (zeros == N)
            decoded[count] = '0';
        else if (ones == N)
            decoded[count] = '1';
        else
            decoded[count] = '?';

        printf("Decoded bit: %c\n", decoded[count]);

        count++;

        if (send(client, "OK", 2, 0) != 2)
            break;
    }

    decoded[count] = '\0';

    printf("\nOriginal data: %s\n", decoded);

    close(client);
    close(server);

    return 0;
}

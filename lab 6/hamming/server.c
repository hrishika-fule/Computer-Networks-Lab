
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Data {
    char codeword[256];
};

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    struct Data d;

    char received[256];
    int bits[256] = {0};
    int n, syndrome = 0;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 1);

    printf("Waiting for sender...\n");

    socklen_t len = sizeof(client);
    client_fd = accept(server_fd, (struct sockaddr *)&client, &len);

    if (client_fd < 0 ||
        recv(client_fd, &d, sizeof(d), MSG_WAITALL) != sizeof(d)) {
        printf("Connection or reception failed!\n");
        close(server_fd);
        return 1;
    }

    n = strlen(d.codeword);

    if (n < 3 || n >= 256) {
        printf("Invalid sender codeword!\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    printf("Sender's Codeword = %s\n", d.codeword);

    printf("\nEnter received codeword: ");
    scanf("%255s", received);

    if (strlen(received) != n) {
        printf("Invalid codeword length!\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    // Convert received bits into integer array
    for (int i = 1; i <= n; i++) {
        if (received[i - 1] != '0' &&
            received[i - 1] != '1') {
            printf("Enter only binary bits!\n");
            close(client_fd);
            close(server_fd);
            return 1;
        }

        bits[i] = received[i - 1] - '0';
    }

    printf("\nReceived Codeword = %s\n", received);

    // Calculate syndrome using even parity
    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if (i & p)
                parity ^= bits[i];
        }

        printf("P%d check = %d\n", p, parity);

        if (parity == 1)
            syndrome += p;
    }

    printf("\nSyndrome = %d\n", syndrome);

    if (syndrome == 0) {
        printf("\nNO ERROR DETECTED!\n");
        printf("Received codeword is accepted.\n");
    }
    else if (syndrome <= n) {
        printf("\nERROR DETECTED at position %d!\n", syndrome);

        // Correct the erroneous bit
        bits[syndrome] = bits[syndrome] ^ 1;

        printf("Error corrected successfully!\n");

        printf("Corrected Codeword = ");

        for (int i = 1; i <= n; i++)
            printf("%d", bits[i]);

        printf("\n");
    }
    else {
        printf("\nInvalid syndrome. Error cannot be corrected.\n");
        printf("Possible multiple-bit error.\n");
    }

    close(client_fd);
    close(server_fd);

    return 0;
}

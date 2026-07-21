#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define N 11

int main()
{
    int s;
    struct sockaddr_in server;

    char bits[100];
    char pn[] = "10110111000";
    char packet[N];
    char ack[2];

    printf("Enter data bits: ");
    scanf("%99s", bits);

    s = socket(AF_INET, SOCK_STREAM, 0);

    if (s < 0) {
        perror("Socket failed");
        return 1;
    }

    // Set server details
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        close(s);
        return 1;
    }

    printf("Connected to server.\n");

    for (int i = 0; bits[i] != '\0'; i++) {

        if (bits[i] != '0' && bits[i] != '1') {
            printf("Invalid input.\n");
            close(s);
            return 1;
        }

        for (int j = 0; j < N; j++) {
            packet[j] = ((bits[i] - '0') ^ (pn[j] - '0')) + '0';
        }

        printf("Bit %c -> Sent: %.*s\n", bits[i], N, packet);

        if (send(s, packet, N, 0) != N) {
            perror("Send failed");
            close(s);
            return 1;
        }

        if (recv(s, ack, 2, MSG_WAITALL) != 2 ||
            memcmp(ack, "OK", 2) != 0) {
            printf("ACK failed.\n");
            close(s);
            return 1;
        }
    }

    close(s);
    return 0;
}

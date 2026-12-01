#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    int s;
    struct sockaddr_in server;

    char data[100];
    char ack[10];

    printf("Enter data: ");
    scanf("%99s", data);

    s = socket(AF_INET, SOCK_STREAM, 0);

    if (s < 0) {
        perror("Socket failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        close(s);
        return 1;
    }

    printf("Connected to server.\n");

    // Send one character at a time
    for (int i = 0; data[i] != '\0'; i++) {

        char frame = data[i];

        printf("Sending frame: %c\n", frame);

        if (send(s, &frame, 1, 0) != 1) {
            printf("Frame sending failed.\n");
            break;
        }

        int n = recv(s, ack, sizeof(ack) - 1, 0);

        if (n <= 0) {
            printf("ACK not received.\n");
            break;
        }

        ack[n] = '\0';

        printf("Acknowledgment received: %s\n", ack);
    }

    close(s);
    return 0;
}

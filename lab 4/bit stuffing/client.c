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

    char data[100], stuffed[200];
    int count = 0, j = 0;

    printf("Enter data bits: ");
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

    for (int i = 0; data[i] != '\0'; i++) {

        if (data[i] != '0' && data[i] != '1') {
            printf("Invalid input.\n");
            close(s);
            return 1;
        }

        stuffed[j++] = data[i];

        if (data[i] == '1')
            count++;
        else
            count = 0;

        if (count == 5) {
            stuffed[j++] = '0';
            count = 0;
        }
    }

    stuffed[j] = '\0';

    printf("Original data: %s\n", data);
    printf("After bit stuffing: %s\n", stuffed);

    send(s, stuffed, j, 0);

    close(s);
    return 0;
}

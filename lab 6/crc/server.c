#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Data {
    char generator[64];
    char codeword[320];
};

void divideCRC(char temp[], char gen[], int len) {
    int gLen = strlen(gen);

    for (int i = 0; i <= len - gLen; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < gLen; j++) {
                temp[i+j] =
                    (temp[i+j] == gen[j]) ? '0' : '1';
            }
            printf("%s\n", temp);
        }
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    struct Data d;

    char received[320], temp[320];
    int frameLen, gLen, error = 0;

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

    frameLen = strlen(d.codeword);
    gLen = strlen(d.generator);

    if (frameLen < gLen || frameLen >= 320 ||
        gLen < 2 || gLen >= 64 ||
        d.generator[0] != '1' ||
        d.generator[gLen-1] != '1') {
        printf("Invalid sender data!\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    printf("Sender's Codeword = %s\n", d.codeword);
    printf("Generator = %s\n", d.generator);

    printf("\nEnter received codeword: ");
    scanf("%319s", received);

    if (strlen(received) != frameLen) {
        printf("Invalid codeword length!\n");
        close(client_fd);
        close(server_fd);
        return 1;
    }

    for (int i = 0; received[i] != '\0'; i++) {
        if (received[i] != '0' && received[i] != '1') {
            printf("Codeword must contain only binary bits!\n");
            close(client_fd);
            close(server_fd);
            return 1;
        }
    }

    printf("\nReceived Codeword = %s\n", received);

    strcpy(temp, received);

    printf("\nCRC Division:\n");
    divideCRC(temp, d.generator, frameLen);

    int remStart = frameLen - gLen + 1;

    printf("\nCRC Remainder = %s\n", temp + remStart);

    for (int i = remStart; i < frameLen; i++) {
        if (temp[i] == '1') {
            error = 1;
            break;
        }
    }

    if (error)
        printf("\nERROR DETECTED! Frame is corrupted.\n");
    else
        printf("\nNO ERROR DETECTED! Frame is accepted.\n");

    close(client_fd);
    close(server_fd);

    return 0;
}

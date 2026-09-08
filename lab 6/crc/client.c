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
    int sock;
    struct sockaddr_in server;
    struct Data d;

    char data[256], temp[320], crc[64];
    int dataLen, gLen;

    printf("Enter data bits: ");
    scanf("%255s", data);

    printf("Enter generator polynomial: ");
    scanf("%63s", d.generator);

    dataLen = strlen(data);
    gLen = strlen(d.generator);

    if (dataLen == 0 || gLen < 2 ||
        dataLen + gLen - 1 >= 320 ||
        d.generator[0] != '1' ||
        d.generator[gLen-1] != '1') {
        printf("Invalid input!\n");
        return 1;
    }

    for (int i = 0; i < dataLen; i++) {
        if (data[i] != '0' && data[i] != '1') {
            printf("Data must contain only binary bits!\n");
            return 1;
        }
    }

    for (int i = 0; i < gLen; i++) {
        if (d.generator[i] != '0' &&
            d.generator[i] != '1') {
            printf("Generator must contain only binary bits!\n");
            return 1;
        }
    }

    strcpy(temp, data);

    for (int i = 0; i < gLen - 1; i++)
        temp[dataLen+i] = '0';

    temp[dataLen+gLen-1] = '\0';

    printf("\n--- SENDER SIDE ---\n");
    printf("Original Data = %s\n", data);
    printf("Generator = %s\n", d.generator);
    printf("After appending zeros = %s\n", temp);

    printf("\nCRC Division:\n");
    divideCRC(temp, d.generator, dataLen);

    strcpy(crc, temp + dataLen);

    strcpy(d.codeword, data);
    strcat(d.codeword, crc);

    printf("\nCRC Remainder = %s\n", crc);
    printf("Final Codeword = %s\n", d.codeword);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        printf("Connection failed!\n");
        close(sock);
        return 1;
    }

    if (send(sock, &d, sizeof(d), 0) != sizeof(d)) {
        printf("Sending failed!\n");
        close(sock);
        return 1;
    }

    printf("\nCodeword sent to receiver successfully!\n");

    close(sock);
    return 0;
}


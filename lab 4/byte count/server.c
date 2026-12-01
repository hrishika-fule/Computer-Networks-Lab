#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_FRAME_SIZE 120
#define MAX_MSG_SIZE 100
#define MAX_FINAL_FRAME 1000

int stringLength(char str[])
{
    int len = 0;

    while (str[len] != '\0')
        len++;

    return len;
}

void clearMemory(void *address, int size)
{
    char *p = (char *)address;

    for (int i = 0; i < size; i++)
        p[i] = 0;
}

int stringToNumber(char str[], int end)
{
    int num = 0;

    for (int i = 0; i < end; i++) {
        if (str[i] < '0' || str[i] > '9')
            return -1;

        num = num * 10 + (str[i] - '0');
    }

    return num;
}

int separateFrame(char frame[], char msg[], int *byteCount)
{
    int k = 0;

    if (frame[0] < '0' || frame[0] > '9')
        return 0;

    *byteCount = frame[0] - '0';

    for (int i = 1; frame[i] != '\0'; i++)
        msg[k++] = frame[i];

    msg[k] = '\0';

    return k == *byteCount;
}

// Separate the combined frame into individual frames
void separateFinalFrame(char finalFrame[])
{
    int len = stringLength(finalFrame);
    int start = 0;
    int frameNo = 1;

    while (start < len) {

        char msg[MAX_MSG_SIZE];
        int k = 0;

        // Read byte count
        if (finalFrame[start] < '0' || finalFrame[start] > '9') {
            printf("Invalid frame: byte count is not valid.\n");
            return;
        }

        int byteCount = finalFrame[start] - '0';

        if (byteCount >= MAX_MSG_SIZE) {
            printf("Invalid frame: message is too large.\n");
            return;
        }

        if (start + byteCount >= len) {
            printf("Invalid frame: byte count mismatch.\n");
            return;
        }

        for (int i = start + 1; i <= start + byteCount; i++)
            msg[k++] = finalFrame[i];

        msg[k] = '\0';

        printf("Frame %d\n", frameNo);
        printf("Byte count: %d\n", byteCount);
        printf("Message: %s\n", msg);

        start = start + byteCount + 1;
        frameNo++;
    }
}

int main()
{
    int server, client;
    struct sockaddr_in address;

    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("Socket creation failed");
        return 1;
    }

    clearMemory(&address, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_port = htons(9000);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server);
        return 1;
    }

    printf("Binding successful\n");

    if (listen(server, 3) < 0) {
        perror("Listen failed");
        close(server);
        return 1;
    }

    printf("Waiting for client connection...\n");

    client = accept(server, NULL, NULL);

    if (client < 0) {
        perror("Accept failed");
        close(server);
        return 1;
    }

    printf("Client connected successfully.\n");

    char finalFrame[MAX_FINAL_FRAME];

    int n = recv(client, finalFrame, sizeof(finalFrame) - 1, 0);

    if (n <= 0) {
        perror("Receive failed");
        close(client);
        close(server);
        return 1;
    }

    finalFrame[n] = '\0';

    printf("Received final frame: %s\n", finalFrame);

    separateFinalFrame(finalFrame);

    char ack[] = "OK";
    send(client, ack, stringLength(ack) + 1, 0);

    close(client);
    close(server);

    return 0;
}

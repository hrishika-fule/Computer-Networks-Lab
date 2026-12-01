#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_MSG_SIZE 100
#define MAX_FRAME_SIZE 120
#define MAX_FINAL_FRAME 1000

struct frames {
    char frame[120];
};

int stringLength(char str[])
{
    int len = 0;
    while (str[len] != '\0')
        len++;

    return len;
}

void removeNewline(char str[])
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            str[i] = '\0';
            return;
        }
    }
}

void numberToString(int num, char str[])
{
    int i = 0;
    char temp[10];

    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }

    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num = num / 10;
    }

    for (int j = 0; j < i; j++)
        str[j] = temp[i - j - 1];

    str[i] = '\0';
}

int matchesAt(char str[], int start, char pattern[], int len)
{
    for (int i = 0; i < len; i++) {
        if (str[start + i] != pattern[i])
            return 0;
    }

    return 1;
}

int createFrame(char msg[], char frame[])
{
    int len = stringLength(msg);
    char count[10];
    int k = 0;

    numberToString(len, count);

    for (int i = 0; count[i] != '\0'; i++)
        frame[k++] = count[i];

    for (int i = 0; msg[i] != '\0'; i++) {
        if (k + 1 >= MAX_FRAME_SIZE)
            return 0;

        frame[k++] = msg[i];
    }

    frame[k] = '\0';
    return 1;
}

void copyCharacters(char dest[], int *pos, char src[], int len)
{
    for (int i = 0; i < len; i++) {
        dest[*pos] = src[i];
        (*pos)++;
    }
}

int main()
{
    int s;
    struct sockaddr_in server;

    s = socket(AF_INET, SOCK_STREAM, 0);

    if (s < 0) {
        printf("socket is not created\n");
        return 1;
    }

    printf("socket is created succesfully\n");

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = INADDR_ANY;

    // Connect to server
    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("there was an error in the connection\n");
        close(s);
        return 1;
    }

    printf("connection is established.\n");

    int n;
    printf("Enter the no.of frames: ");
    scanf("%d", &n);

    struct frames f[n];
    getchar();

    for (int i = 0; i < n; i++) {

        char msg[MAX_MSG_SIZE];
        char frame[MAX_FRAME_SIZE];

        printf("Enter message or bits: ");

        if (fgets(msg, sizeof(msg), stdin) == NULL) {
            printf("failed to read message\n");
            close(s);
            return 1;
        }

        removeNewline(msg);

        if (!createFrame(msg, frame)) {
            printf("frame is too large\n");
            close(s);
            return 1;
        }

        int j = 0;
        copyCharacters(f[i].frame, &j, frame, 120);

        printf("Original message: %s\n", msg);
        printf("Byte count: %d\n", stringLength(msg));
        printf("Frame: %s\n", frame);
    }

    int j = 0;
    char final_frame[MAX_FINAL_FRAME];

    for (int i = 0; i < n; i++) {
        copyCharacters(final_frame, &j, f[i].frame,
                       stringLength(f[i].frame));
    }

    final_frame[j] = '\0';

    printf("Final frame: %s\n", final_frame);

    send(s, final_frame, stringLength(final_frame) + 1, 0);

    char ack[10];

    int received = recv(s, ack, sizeof(ack) - 1, 0);

    if (received > 0) {
        ack[received] = '\0';

        if (received >= 2 && matchesAt(ack, 0, "OK", 2))
            printf("Acknowledgment received.\n");
    }
    else {
        perror("Receive failed");
        close(s);
        return 1;
    }

    close(s);
    return 0;
}

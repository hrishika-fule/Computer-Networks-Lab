
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct Data {
    int m, packets, sw, lostCount;
    int lost[256];
    float tt, tp;
};

int main() {
    int sock;
    struct sockaddr_in server;
    struct Data d;
    float totalTime;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter sequence number bits: ");
    scanf("%d", &d.m);

    printf("Enter Transmission Time (TT) in ms: ");
    scanf("%f", &d.tt);

    printf("Enter Propagation Time (TP) in ms: ");
    scanf("%f", &d.tp);

    if (d.m < 1 || d.m > 8) {
        printf("Invalid sequence number bits!\n");
        close(sock);
        return 1;
    }

    int maxSW = (1 << d.m) - 1;

    printf("Enter number of packets: ");
    scanf("%d", &d.packets);

    printf("Enter Sliding Window Size (1 to %d): ", maxSW);
    scanf("%d", &d.sw);

    printf("Enter number of lost packets: ");
    scanf("%d", &d.lostCount);

    if (d.packets < 1 || d.packets > 256 ||
        d.sw < 1 || d.sw > maxSW ||
        d.lostCount < 0 || d.lostCount > d.packets ||
        d.tt <= 0 || d.tp < 0) {
        printf("Invalid input!\n");
        close(sock);
        return 1;
    }

    printf("Enter lost packet numbers (1 to %d):\n", d.packets);

    for (int i = 0; i < d.lostCount; i++) {
        scanf("%d", &d.lost[i]);
    }

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    send(sock, &d, sizeof(d), 0);

    recv(sock, &totalTime, sizeof(totalTime), MSG_WAITALL);

    printf("\nTotal Transmission Time: %.2f ms\n", totalTime);

    close(sock);
    return 0;
}

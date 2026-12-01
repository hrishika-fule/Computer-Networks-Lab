#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Data {
    int m, packets;
    float TT, TP;
};

int main() {
    int sock;
    struct sockaddr_in server;
    struct Data d;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("Enter number of sequence number bits: ");
    scanf("%d", &d.m);

    printf("Enter Transmission Time (ms): ");
    scanf("%f", &d.TT);

    printf("Enter Propagation Time (ms): ");
    scanf("%f", &d.TP);

    printf("Enter number of packets: ");
    scanf("%d", &d.packets);

    if (d.m < 1 || d.m > 10 || d.TT <= 0 ||
        d.TP < 0 || d.packets < 1 || d.packets > 2000) {
        printf("Invalid input!\n");
        close(sock);
        return 1;
    }

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    send(sock, &d, sizeof(d), 0);

    printf("\nData sent to server successfully!\n");

    close(sock);
    return 0;
}

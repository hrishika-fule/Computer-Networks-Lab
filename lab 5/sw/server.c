
#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Data {
    int m, packets;
    float TT, TP;
};

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server, client;
    struct Data d;

    float T[2000], A[2000], O[2000];
    float startTime = 0, totalTime = 0;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 1);

    printf("Waiting for client...\n");

    socklen_t len = sizeof(client);
    client_fd = accept(server_fd, (struct sockaddr *)&client, &len);

    recv(client_fd, &d, sizeof(d), MSG_WAITALL);

    int SN = 1 << d.m;
    int SW = SN;

    printf("\nSequence Number Bits = %d\n", d.m);
    printf("Sequence Number Space = 2^%d = %d\n", d.m, SN);
    printf("Maximum Window Size = %d\n", SW);
    printf("Number of Packets = %d\n", d.packets);

    int windowNo = 1;

    for (int i = 0; i < d.packets; ) {

        int count = d.packets - i;

        if (count > SW)
            count = SW;

        printf("\nWindow %d: Packets %d to %d\n",
               windowNo, i + 1, i + count);

        for (int j = 0; j < count; j++) {

            int p = i + j;

            T[p] = startTime + (j + 1) * d.TT;
            O[p] = T[p] + d.TP;
            A[p] = O[p] + d.TP;

            printf("Packet %d sent successfully.\n", p + 1);
            printf("ACK %d received successfully.\n", p + 1);
        }

        totalTime = A[i + count - 1];

        printf("Window %d completed. Sender moves to next window.\n",
               windowNo);

        startTime = totalTime;

        i = i + count;
        windowNo++;
    }

    printf("T = Transmission Completion Time\n");
    printf("O = Packet Arrival Time\n");
    printf("A = ACK Arrival Time\n");

    printf("\nPacket\tT(ms)\tO(ms)\tA(ms)\n");

    for (int i = 0; i < d.packets; i++) {
        printf("%d\t%.2f\t%.2f\t%.2f\n",
               i + 1, T[i], O[i], A[i]);
    }

    printf("\nTotal Transmission Time = %.2f ms\n", totalTime);

    close(client_fd);
    close(server_fd);

    return 0;
}

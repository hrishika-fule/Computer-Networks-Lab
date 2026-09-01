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
    int server, client;
    struct sockaddr_in addr;
    struct Data d;

    int sn, maxSW;
    int isLost[257] = {0};

    float T[256], A[256], O[256];
    float totalTime = 0;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server, 1);

    printf("Server waiting for client...\n");
    client = accept(server, NULL, NULL);

    recv(client, &d, sizeof(d), MSG_WAITALL);

    if (d.m < 1 || d.m > 8 || d.packets < 1 ||
        d.packets > 256 || d.sw < 1 ||
        d.tt <= 0 || d.tp < 0 ||
        d.lostCount < 0 || d.lostCount > d.packets) {
        printf("Invalid input!\n");
        close(client);
        close(server);
        return 1;
    }

    sn = 1 << d.m;
    maxSW = sn / 2;

    if (d.sw > maxSW) {
        printf("Invalid window size!\n");
        close(client);
        close(server);
        return 1;
    }

    for (int i = 0; i < d.lostCount; i++) {
        int p = d.lost[i];

        if (p < 1 || p > d.packets || isLost[p]) {
            printf("Invalid or duplicate lost packet!\n");
            close(client);
            close(server);
            return 1;
        }

        isLost[p] = 1;
    }


    printf("\nSequence Number Bits = %d\n", d.m);
    printf("Number of Sequence Numbers = 2^%d = %d\n", d.m, sn);
    printf("Maximum Window Size = SN / 2 = %d\n", maxSW);
    printf("Actual Window Size = %d\n", d.sw);
    printf("Total Packets = %d\n", d.packets);
    printf("Lost Packets = %d\n", d.lostCount);

    float timeout = d.tt + (2 * d.tp);

    printf("\nTimeout = TT + 2*TP = %.2f ms\n", timeout);

    int start = 1;

    while (start <= d.packets) {

        int end = start + d.sw - 1;

        if (end > d.packets)
            end = d.packets;

        int lostCount = 0;
        int retryIndex = 0;

        float baseTime = totalTime;

        printf("\nSending Window %d to %d\n", start, end);

        for (int i = start; i <= end; i++) {

            printf("\nSending Packet %d...\n", i);

            if (isLost[i]) {
                lostCount++;
                printf("Packet %d LOST!\n", i);
                printf("ACK not received for Packet %d.\n", i);
            }
            else {
                printf("Packet %d received successfully.\n", i);

                if (lostCount > 0)
                    printf("Packet %d buffered by receiver.\n", i);

                printf("ACK %d received successfully.\n", i);
            }
        }

        for (int i = start; i <= end; i++) {

            if (!isLost[i]) {
                T[i - 1] = baseTime + (i - start + 1) * d.tt;
                O[i - 1] = T[i - 1] + d.tp;
                A[i - 1] = O[i - 1] + d.tp;
            }
        }

        int count = end - start + 1;

        if (lostCount > 0) {

            printf("\nTimeout! Retransmitting only lost packets.\n");

            for (int i = start; i <= end; i++) {

                if (isLost[i]) {

                    retryIndex++;

                    printf("\nRetransmitting Packet %d...\n", i);
                    printf("Packet %d received successfully.\n", i);
                    printf("ACK %d received successfully.\n", i);

                    T[i - 1] = baseTime + (count * d.tt)
                               + timeout + (retryIndex * d.tt);

                    O[i - 1] = T[i - 1] + d.tp;
                    A[i - 1] = O[i - 1] + d.tp;
                }
            }

            totalTime += (count * d.tt) + timeout
                         + (lostCount * d.tt) + (2 * d.tp);
        }
        else {

            totalTime += (count * d.tt) + (2 * d.tp);
        }

        start = end + 1;
    }

    printf("\nPacket\tT\tA\tO\n");

    for (int i = 0; i < d.packets; i++) {
        printf("%d\t%.2f\t%.2f\t%.2f\n",
               i + 1, T[i], A[i], O[i]);
    }

    printf("\nTimeout = TT + 2*TP\n");
    printf("        = %.2f + 2(%.2f) = %.2f ms\n",
           d.tt, d.tp, timeout);

    printf("Total Transmission Time = %.2f ms\n", totalTime);

    send(client, &totalTime, sizeof(totalTime), 0);

    close(client);
    close(server);

    return 0;
}

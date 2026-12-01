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
    maxSW = sn - 1;

    if (d.sw > maxSW) {
        printf("Invalid window size!\n");
        close(client);
        close(server);
        return 1;
    }

    // Mark lost packets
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

    printf("Sequence Number Bits = %d\n", d.m);
    printf("Number of Sequence Numbers = 2^%d = %d\n", d.m, sn);
    printf("Maximum Window Size = %d\n", maxSW);
    printf("Actual Window Size = %d\n", d.sw);
    printf("Total Packets = %d\n", d.packets);
    printf("Lost Packets = %d\n", d.lostCount);

    float timeout = d.tt + (2 * d.tp);

    printf("\nTimeout = TT + 2*TP = %.2f ms\n", timeout);

    int start = 1;

    // Send packets window by window
    while (start <= d.packets) {

        int end = start + d.sw - 1;

        if (end > d.packets)
            end = d.packets;

        int firstLost = 0;

        printf("\nSending Window %d to %d\n", start, end);

        // Find first lost packet in this window
        for (int i = start; i <= end; i++) {
            if (isLost[i]) {
                firstLost = i;
                break;
            }
        }

        // Initial transmission
        for (int i = start; i <= end; i++) {
            printf("\nSending Packet %d...\n", i);

            if (firstLost == 0 || i < firstLost) {
                printf("Packet %d received successfully.\n", i);
                printf("ACK %d received.\n", i + 1);
            }
            else if (i == firstLost) {
                printf("Packet %d LOST!\n", i);
                printf("ACK not received for Packet %d.\n", i);
            }
            else {
                printf("Packet %d discarded (out of order).\n", i);
                printf("Duplicate ACK received.\n");
            }
        }

        // Calculate time for this window
        int count = end - start + 1;
        float baseTime = totalTime;

        if (firstLost == 0) {

            // All packets received successfully
            for (int i = start; i <= end; i++) {
                T[i - 1] = baseTime + (i - start + 1) * d.tt;
                O[i - 1] = T[i - 1] + d.tp;
                A[i - 1] = O[i - 1] + d.tp;
            }

            totalTime += (count * d.tt) + (2 * d.tp);
        }
        else {

            printf("\nTimeout! Go-Back-N retransmission starts.\n");

            // Packets before the lost packet were successful
            for (int i = start; i < firstLost; i++) {
                T[i - 1] = baseTime + (i - start + 1) * d.tt;
                O[i - 1] = T[i - 1] + d.tp;
                A[i - 1] = O[i - 1] + d.tp;
            }

            // Retransmit lost packet and all following packets
            int retryCount = end - firstLost + 1;

            for (int i = firstLost; i <= end; i++) {
                printf("\nRetransmitting Packet %d...\n", i);
                printf("Packet %d received successfully.\n", i);
                printf("ACK %d received.\n", i + 1);

                T[i - 1] = baseTime + (count * d.tt)
                           + timeout + (i - firstLost + 1) * d.tt;

                O[i - 1] = T[i - 1] + d.tp;
                A[i - 1] = O[i - 1] + d.tp;
            }

            printf("\nRetransmitted Packets = %d\n", retryCount);

            totalTime += (count * d.tt) + timeout
                         + (retryCount * d.tt) + (2 * d.tp);
        }

        start = end + 1;
    }

    // Display arrays
    printf("Packet\tT\tA\tO\n");

    for (int i = 0; i < d.packets; i++) {
        printf("%d\t%.2f\t%.2f\t%.2f\n",
               i + 1, T[i], A[i], O[i]);
    }

    // Display total time

    printf("\nTotal Transmission Time = %.2f ms\n", totalTime);

    send(client, &totalTime, sizeof(totalTime), 0);

    close(client);
    close(server);

    return 0;
}

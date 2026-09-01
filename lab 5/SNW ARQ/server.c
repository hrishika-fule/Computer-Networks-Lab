#include <stdio.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

struct Data {
    int packets;
    int lost;
    float tt;
    float tp;
};

int main() {
    int server, client;
    struct sockaddr_in addr;
    struct Data d;
    float time, totalTime = 0;

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server, 1);

    printf("Server waiting for client...\n");

    client = accept(server, NULL, NULL);

    recv(client, &d, sizeof(d), MSG_WAITALL);

    printf("\nNumber of Packets: %d", d.packets);
    printf("\nLost Packets: %d", d.lost);
    printf("\nTransmission Time (TT): %.2f ms", d.tt);
    printf("\nPropagation Time (TP): %.2f ms\n", d.tp);

    time = d.tt + (2 * d.tp);

    // Calculate total transmission time
    for (int i = 1; i <= d.packets; i++) {
        printf("\nSending Packet %d...", i);

        if (i <= d.lost) {
            printf("\nPacket %d lost!", i);
            printf("\nWaiting for timeout...");
            totalTime += time;

            printf("\nRetransmitting Packet %d...", i);
        }

        printf("\nPacket %d received successfully.", i);
        printf("\nACK %d sent.", i);

        totalTime += time;
    }

    printf("\n\nTotal Transmission Time: %.2f ms\n", totalTime);

    // Send total time to client
    send(client, &totalTime, sizeof(totalTime), 0);

    close(client);
    close(server);

    return 0;
}

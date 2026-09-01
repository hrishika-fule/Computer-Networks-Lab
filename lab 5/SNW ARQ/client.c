#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct data {
    int packets;
    int lost;
    float tt, tp;
};

int main()
{
    int s;
    struct sockaddr_in server;
    struct data d;
    float totalTime;

    printf("Enter number of packets: ");
    scanf("%d", &d.packets);

    printf("Enter number of lost packets: ");
    scanf("%d", &d.lost);

    printf("Enter transmission time (TT): ");
    scanf("%f", &d.tt);

    printf("Enter propagation time (TP): ");
    scanf("%f", &d.tp);

    if (d.packets <= 0 || d.lost < 0 ||
        d.lost > d.packets || d.tt < 0 || d.tp < 0) {
        printf("Invalid input.\n");
        return 1;
    }

    s = socket(AF_INET, SOCK_STREAM, 0);

    if (s < 0) {
        perror("Socket failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        close(s);
        return 1;
    }

    printf("\nConnected to server.\n");

    send(s, &d, sizeof(d), 0);

    if (recv(s, &totalTime, sizeof(totalTime), MSG_WAITALL) != sizeof(totalTime)) {
        printf("Failed to receive result.\n");
        close(s);
        return 1;
    }

    printf("\nTotal transmission time: %.2f\n", totalTime);

    close(s);
    return 0;
}

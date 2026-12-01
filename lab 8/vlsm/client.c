#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 9000
#define MAX 20

struct Input {
    char ip[16];
    int prefix;
    int count;
    int hosts[MAX];
};

int main() {
    int clientSocket;
    struct sockaddr_in serverAddress;
    struct Input input;
    char result[10000];

    printf("Enter Network IP Address: ");
    scanf("%15s", input.ip);

    struct in_addr checkIP;

    if (inet_pton(AF_INET, input.ip, &checkIP) != 1) {
        printf("Invalid IP address!\n");
        return 0;
    }

    printf("Enter Existing Prefix (0-30): ");
    scanf("%d", &input.prefix);

    printf("Enter Number of Subnets Required (1-20): ");
    scanf("%d", &input.count);

    if (input.prefix < 0 || input.prefix > 30 ||
        input.count < 1 || input.count > MAX) {
        printf("Invalid input!\n");
        return 0;
    }

    for (int i = 0; i < input.count; i++) {
        printf("Enter hosts required for Subnet %d: ", i + 1);
        scanf("%d", &input.hosts[i]);

        if (input.hosts[i] < 1) {
            printf("Invalid host requirement!\n");
            return 0;
        }
    }

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (struct sockaddr *)&serverAddress,
                sizeof(serverAddress)) < 0) {
        printf("Connection failed!\n");
        close(clientSocket);
        return 0;
    }

    send(clientSocket, &input, sizeof(input), 0);

    int bytes = recv(clientSocket, result, sizeof(result) - 1, 0);

    if (bytes > 0) {
        result[bytes] = '\0';
        printf("\nResult received from Server:\n%s\n", result);
    } else {
        printf("No response received from server.\n");
    }

    close(clientSocket);

    return 0;
}

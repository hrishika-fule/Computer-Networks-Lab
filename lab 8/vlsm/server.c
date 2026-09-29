#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 9000
#define MAX 20

struct Input {
    char ip[16];
    int prefix;
    int count;
    int hosts[MAX];
};

struct Subnet {
    int hosts;
    int prefix;
    uint64_t size;
    int originalNumber;
};

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress;
    struct Input input;
    struct Subnet subnet[MAX];
    char result[10000] = "";

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr *)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    printf("Server waiting for client...\n");

    clientSocket = accept(serverSocket, NULL, NULL);

    int received = recv(clientSocket, &input, sizeof(input), 0);

    if (received != sizeof(input)) {
        strcpy(result, "Could not receive complete input!");
        send(clientSocket, result, strlen(result) + 1, 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    struct in_addr givenIP;

    if (inet_pton(AF_INET, input.ip, &givenIP) != 1 ||
        input.prefix < 0 || input.prefix > 30 ||
        input.count < 1 || input.count > MAX) {

        strcpy(result, "Invalid input received!");
        send(clientSocket, result, strlen(result) + 1, 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    for (int i = 0; i < input.count; i++) {
        if (input.hosts[i] < 1) {
            strcpy(result, "Invalid host requirement!");
            send(clientSocket, result, strlen(result) + 1, 0);
            close(clientSocket);
            close(serverSocket);
            return 0;
        }

        subnet[i].hosts = input.hosts[i];
        subnet[i].originalNumber = i + 1;

        uint64_t size = 1;

        while (size < (uint64_t)input.hosts[i] + 2) {
            size *= 2;
        }

        subnet[i].size = size;

        int hostBits = 0;
        uint64_t temp = size;

        while (temp > 1) {
            temp /= 2;
            hostBits++;
        }

        subnet[i].prefix = 32 - hostBits;
    }

    // Sort subnets from largest to smallest
    for (int i = 0; i < input.count - 1; i++) {
        for (int j = i + 1; j < input.count; j++) {
            if (subnet[i].size < subnet[j].size) {
                struct Subnet temp = subnet[i];
                subnet[i] = subnet[j];
                subnet[j] = temp;
            }
        }
    }

    uint32_t originalMask = (input.prefix == 0) ? 0 :
        (0xFFFFFFFFu << (32 - input.prefix));

    uint32_t networkIP = ntohl(givenIP.s_addr) & originalMask;

    uint64_t totalAvailable = 1ULL << (32 - input.prefix);
    uint64_t used = 0;

    for (int i = 0; i < input.count; i++) {
        used += subnet[i].size;
    }

    if (used > totalAvailable) {
        strcpy(result, "Not enough IP addresses for the required subnets!");
        send(clientSocket, result, strlen(result) + 1, 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    sprintf(result,
        "\n"
        "Original Network : %s/%d\n"
        "Number of Subnets: %d\n\n",
        input.ip, input.prefix, input.count);

    strcat(result,
        "Subnet   Hosts   Network ID       Prefix   Subnet Mask       First Host        Last Host         Broadcast\n");
    strcat(result,
        "----------------------------------------------------------------------------------------------------------\n");

    uint64_t currentIP = networkIP;

    for (int i = 0; i < input.count; i++) {
        uint64_t network = currentIP;
        uint64_t broadcast = network + subnet[i].size - 1;
        uint64_t first = network + 1;
        uint64_t last = broadcast - 1;

        uint32_t mask = subnet[i].prefix == 0 ? 0 :
            (0xFFFFFFFFu << (32 - subnet[i].prefix));

        struct in_addr address;
        char networkText[INET_ADDRSTRLEN];
        char firstText[INET_ADDRSTRLEN];
        char lastText[INET_ADDRSTRLEN];
        char broadcastText[INET_ADDRSTRLEN];
        char maskText[INET_ADDRSTRLEN];

        address.s_addr = htonl((uint32_t)network);
        inet_ntop(AF_INET, &address, networkText, sizeof(networkText));

        address.s_addr = htonl((uint32_t)first);
        inet_ntop(AF_INET, &address, firstText, sizeof(firstText));

        address.s_addr = htonl((uint32_t)last);
        inet_ntop(AF_INET, &address, lastText, sizeof(lastText));

        address.s_addr = htonl((uint32_t)broadcast);
        inet_ntop(AF_INET, &address, broadcastText, sizeof(broadcastText));

        address.s_addr = htonl(mask);
        inet_ntop(AF_INET, &address, maskText, sizeof(maskText));

        char line[500];

        snprintf(line, sizeof(line),
            "%-9d%-8d%-17s/%-8d%-18s%-18s%-18s%s\n",
            subnet[i].originalNumber,
            subnet[i].hosts,
            networkText,
            subnet[i].prefix,
            maskText,
            firstText,
            lastText,
            broadcastText);

        strcat(result, line);

        currentIP += subnet[i].size;
    }

    strcat(result, "\nVLSM subnetting completed successfully!\n");

    send(clientSocket, result, strlen(result) + 1, 0);

    printf("VLSM calculations completed!\n");

    close(clientSocket);
    close(serverSocket);

    return 0;
}

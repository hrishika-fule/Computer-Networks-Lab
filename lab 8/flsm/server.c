#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 9000

struct Input {
    char ip[16];
    int prefix;
    int required;
};

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress;
    struct Input input;
    char result[60000] = "";

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr *)&serverAddress,
         sizeof(serverAddress));

    listen(serverSocket, 1);

    printf("Server waiting for client...\n");

    clientSocket = accept(serverSocket, NULL, NULL);

    recv(clientSocket, &input, sizeof(input), 0);

    struct in_addr givenIP;

    if (inet_pton(AF_INET, input.ip, &givenIP) != 1 ||
        input.prefix < 0 || input.prefix > 30 ||
        input.required < 1 || input.required > 256) {

        strcpy(result, "Invalid input received!");
        send(clientSocket, result, strlen(result) + 1, 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    int borrowed = 0;
    int totalSubnets = 1;

    while (totalSubnets < input.required) {
        totalSubnets *= 2;
        borrowed++;
    }

    int newPrefix = input.prefix + borrowed;

    if (newPrefix > 30) {
        strcpy(result, "Not enough host bits to create these subnets!");
        send(clientSocket, result, strlen(result) + 1, 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    int hostBits = 32 - newPrefix;

    uint32_t mask = (input.prefix == 0) ? 0 :
                    (0xFFFFFFFFu << (32 - input.prefix));

    uint32_t networkIP = ntohl(givenIP.s_addr) & mask;

    uint32_t newMask = (newPrefix == 0) ? 0 :
                       (0xFFFFFFFFu << (32 - newPrefix));

    uint64_t subnetSize = 1ULL << hostBits;
    uint64_t totalHosts = subnetSize - 2;

    struct in_addr maskIP;
    char maskText[INET_ADDRSTRLEN];

    maskIP.s_addr = htonl(newMask);
    inet_ntop(AF_INET, &maskIP, maskText, sizeof(maskText));

    sprintf(result,
        "\n"
        "Original Prefix     : /%d\n"
        "Bits Borrowed       : %d\n"
        "New Prefix          : /%d\n"
        "New Subnet Mask     : %s\n"
        "Subnets Required    : %d\n"
        "Subnets Created     : %d\n"
        "Usable Hosts/Subnet : %llu\n\n",
        input.prefix, borrowed, newPrefix, maskText,
        input.required, totalSubnets,
        (unsigned long long)totalHosts);

    strcat(result,
        "Subnet   Network ID       First Host        Last Host         Broadcast\n");
    strcat(result,
        "--------------------------------------------------------------------------\n");

    for (int i = 0; i < totalSubnets; i++) {
        uint64_t network = (uint64_t)networkIP + i * subnetSize;
        uint64_t first = network + 1;
        uint64_t broadcast = network + subnetSize - 1;
        uint64_t last = broadcast - 1;

        char line[200] = "";
        char temp[INET_ADDRSTRLEN];
        struct in_addr ip;

        sprintf(line, "%-9d", i + 1);

        ip.s_addr = htonl((uint32_t)network);
        inet_ntop(AF_INET, &ip, temp, sizeof(temp));
        sprintf(line + strlen(line), "%-18s", temp);

        ip.s_addr = htonl((uint32_t)first);
        inet_ntop(AF_INET, &ip, temp, sizeof(temp));
        sprintf(line + strlen(line), "%-18s", temp);

        ip.s_addr = htonl((uint32_t)last);
        inet_ntop(AF_INET, &ip, temp, sizeof(temp));
        sprintf(line + strlen(line), "%-18s", temp);

        ip.s_addr = htonl((uint32_t)broadcast);
        inet_ntop(AF_INET, &ip, temp, sizeof(temp));
        sprintf(line + strlen(line), "%s\n", temp);

        strcat(result, line);
    }

    send(clientSocket, result, strlen(result) + 1, 0);

    printf("Subnetting completed successfully!\n");

    close(clientSocket);
    close(serverSocket);

    return 0;
}

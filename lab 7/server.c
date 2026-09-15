#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int serverSocket, clientSocket;
    struct sockaddr_in server, client;
    socklen_t clientSize = sizeof(client);
    char ip[100], result[1000];

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr *)&server, sizeof(server));
    listen(serverSocket, 1);

    printf("Server waiting for client...\n");

    clientSocket = accept(serverSocket,
                          (struct sockaddr *)&client, &clientSize);

    recv(clientSocket, ip, sizeof(ip) - 1, 0);

    int a, b, c, d, pos = 0;
    int valid = 1;

    if (sscanf(ip, "%d.%d.%d.%d%n", &a, &b, &c, &d, &pos) != 4)
        valid = 0;

    // Check for extra characters
    for (int i = pos; ip[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)ip[i]))
            valid = 0;
    }

    if (valid && (a < 0 || a > 255 || b < 0 || b > 255 ||
                  c < 0 || c > 255 || d < 0 || d > 255))
        valid = 0;

    if (!valid)
    {
        snprintf(result, sizeof(result), "Invalid IP address!");
    }
    else
    {
        if (a == 0)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Reserved address range (0.x.x.x).", a, b, c, d);
        }
        else if (a == 127)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Reserved for Loopback.", a, b, c, d);
        }
        else if (a >= 1 && a <= 126)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Class: A\n"
                     "Default Subnet Mask: 255.0.0.0\n"
                     "Network ID: %d\n"
                     "Host ID: %d.%d.%d\n"
                     "Network Bits: 8\n"
                     "Host Bits: 24\n"
                     "Usable Hosts: 16777214",
                     a, b, c, d, a, b, c, d);
        }
        else if (a >= 128 && a <= 191)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Class: B\n"
                     "Default Subnet Mask: 255.255.0.0\n"
                     "Network ID: %d.%d\n"
                     "Host ID: %d.%d\n"
                     "Network Bits: 16\n"
                     "Host Bits: 16\n"
                     "Usable Hosts: 65534",
                     a, b, c, d, a, b, c, d);
        }
        else if (a >= 192 && a <= 223)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Class: C\n"
                     "Default Subnet Mask: 255.255.255.0\n"
                     "Network ID: %d.%d.%d\n"
                     "Host ID: %d\n"
                     "Network Bits: 24\n"
                     "Host Bits: 8\n"
                     "Usable Hosts: 254",
                     a, b, c, d, a, b, c, d);
        }
        else if (a >= 224 && a <= 239)
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Class: D\n"
                     "Purpose: Multicast",
                     a, b, c, d);
        }
        else
        {
            snprintf(result, sizeof(result),
                     "IP Address: %d.%d.%d.%d\n"
                     "Class: E\n"
                     "Purpose: Experimental",
                     a, b, c, d);
        }
    }

    send(clientSocket, result, strlen(result) + 1, 0);

    printf("IP received: %s\n", ip);
    printf("Analysis sent to client.\n");

    close(clientSocket);
    close(serverSocket);

    return 0;
}

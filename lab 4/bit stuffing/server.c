#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main()
{
    int server, client;
    struct sockaddr_in address;

    char stuffed[200], data[200];
    int count = 0, j = 0;

    server = socket(AF_INET, SOCK_STREAM, 0);

    if (server < 0) {
        perror("Socket failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(9000);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server);
        return 1;
    }

    listen(server, 3);

    printf("Waiting for client...\n");

    client = accept(server, NULL, NULL);

    if (client < 0) {
        perror("Accept failed");
        close(server);
        close(client);
        return 1;
    }

    printf("Client connected.\n");

    int n = recv(client, stuffed, sizeof(stuffed) - 1, 0);

    if (n <= 0) {
        printf("No data received.\n");
        close(client);
        close(server);
        return 1;
    }

    stuffed[n] = '\0';

    printf("Received stuffed data: %s\n", stuffed);

    // Remove stuffed zeros
    for (int i = 0; i < n; i++) {

        data[j++] = stuffed[i];

        if (stuffed[i] == '1')
            count++;
        else
            count = 0;

        // Skip the extra 0 after five consecutive 1s
        if (count == 5) {
            if (i + 1 < n && stuffed[i + 1] == '0')
                i++;

            count = 0;
        }
    }

    data[j] = '\0';

    printf("After bit destuffing: %s\n", data);

    close(client);
    close(server);

    return 0;
}

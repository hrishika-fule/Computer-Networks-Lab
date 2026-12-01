#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

struct Data {
    char codeword[256];
};

int main() {
    int sock, m, r = 0, n;
    int bits[256] = {0};
    char data[200];
    struct sockaddr_in server;
    struct Data d;

    printf("Enter data bits: ");
    scanf("%199s", data);

    m = strlen(data);

    if (m == 0 || m > 200) {
        printf("Invalid data length!\n");
        return 1;
    }

    for (int i = 0; i < m; i++) {
        if (data[i] != '0' && data[i] != '1') {
            printf("Enter only binary bits!\n");
            return 1;
        }
    }

    while ((1 << r) < m + r + 1)
        r++;

    n = m + r;

    printf("\n--- SENDER SIDE ---\n");
    printf("Data Bits = %s\n", data);
    printf("Number of Data Bits = %d\n", m);
    printf("Number of Parity Bits = %d\n", r);
    printf("Total Codeword Length = %d\n", n);

    int j = 0;

    for (int i = 1; i <= n; i++) {
        if ((i & (i - 1)) != 0) {
            bits[i] = data[j] - '0';
            j++;
        }
    }

    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;

        for (int i = 1; i <= n; i++) {
            if ((i & p) && i != p)
                parity ^= bits[i];
        }

        bits[p] = parity;

        printf("P%d = %d\n", p, parity);
    }

    for (int i = 1; i <= n; i++)
        d.codeword[i - 1] = bits[i] + '0';

    d.codeword[n] = '\0';

    printf("\nFinal Hamming Codeword = %s\n", d.codeword);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        printf("Connection failed!\n");
        close(sock);
        return 1;
    }

    if (send(sock, &d, sizeof(d), 0) != sizeof(d)) {
        printf("Sending failed!\n");
        close(sock);
        return 1;
    }

    printf("\nCodeword sent to receiver successfully!\n");

    close(sock);
    return 0;
}

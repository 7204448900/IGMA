#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define GROUP "239.1.1.1"

int main()
{
    int sock;
    struct sockaddr_in addr;
    char message[100];

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("socket");
        return 1;
    }

    // Configure multicast destination
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr(GROUP);

    printf("Enter message (type exit to stop):\n");

    while (1)
    {
        printf("> ");
        fgets(message, sizeof(message), stdin);

        if (strncmp(message, "exit", 4) == 0)
            break;

        sendto(sock, message, strlen(message), 0,
               (struct sockaddr *)&addr, sizeof(addr));

        printf("Multicast message sent\n");
    }

    close(sock);
    return 0;
}

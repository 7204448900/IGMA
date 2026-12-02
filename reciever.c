#include <stdio.h>
#include <stdlib.h>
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
    struct ip_mreq mreq;
    char buffer[1024];

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("socket");
        return 1;
    }

    // Allow reuse of the port
    int reuse = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR,
               &reuse, sizeof(reuse));

    // Configure receiver address
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // Bind socket to port
    if (bind(sock, (struct sockaddr *)&addr,
             sizeof(addr)) < 0)
    {
        perror("bind");
        close(sock);
        return 1;
    }

    // Configure multicast group
    mreq.imr_multiaddr.s_addr = inet_addr(GROUP);
    mreq.imr_interface.s_addr = htonl(INADDR_ANY);

    // Join multicast group
    if (setsockopt(sock, IPPROTO_IP, IP_ADD_MEMBERSHIP,
                   &mreq, sizeof(mreq)) < 0)
    {
        perror("IP_ADD_MEMBERSHIP");
        close(sock);
        return 1;
    }

    printf("Joined multicast group %s\n", GROUP);
    printf("Waiting for messages...\n");

    while (1)
    {
        int n = recvfrom(sock, buffer, sizeof(buffer) - 1,
                         0, NULL, NULL);

        if (n < 0)
        {
            perror("recvfrom");
            break;
        }

        buffer[n] = '\0';
        printf("Received: %s\n", buffer);
    }

    // Leave multicast group
    setsockopt(sock, IPPROTO_IP, IP_DROP_MEMBERSHIP,
               &mreq, sizeof(mreq));

    close(sock);
    return 0;
}

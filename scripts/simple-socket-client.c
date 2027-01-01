/* ============================================================================
TS NOT RIGHT, COME BACK NEEDED!!!
============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char **argv) {

    char *server_ip = argv[1];
    char *end;
    long server_port = strtol(argv[2], &end, 10);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) != 1) {
        printf("Invalid IP address.\n");
        close(sockfd);
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr,
                sizeof(server_addr)) == -1) {
        perror("Connection failed");
        close(sockfd);
        return 1;
    }

    printf("Successfully connected to %s:%ld\n",
           server_ip, server_port);

    close(sockfd);

    return 0;
}

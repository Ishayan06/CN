#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")  // Link against Winsock library

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <Receiver_IP> <Receiver_Port>\n", argv[0]);
        return 1;
    }

    char *receiver_ip = argv[1];
    int receiver_port = atoi(argv[2]);

    WSADATA wsa;
    SOCKET sockfd;
    struct sockaddr_in receiverAddr;
    int addr_size = sizeof(receiverAddr);
    char buffer[BUFFER_SIZE];

    // 1. Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    // 2. Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // 3. Setup receiver address
    memset(&receiverAddr, 0, sizeof(receiverAddr));
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(receiver_port);
    receiverAddr.sin_addr.s_addr = inet_addr(receiver_ip);

    printf("UDP Sender started. Type messages (type 'exit' to quit)\n");

    while (1) {
        // 4. Take user input
        printf("You: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';  // Remove newline

        // 5. Send message
        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&receiverAddr, addr_size);

        // Exit condition
        if (strcmp(buffer, "exit") == 0) {
            printf("Exiting...\n");
            break;
        }

        // 6. Receive reply
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0,
                         (struct sockaddr *)&receiverAddr, &addr_size);
        if (n == SOCKET_ERROR) {
            printf("recvfrom failed: %d\n", WSAGetLastError());
            break;
        }

        buffer[n] = '\0';
        printf("Receiver: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Receiver requested exit. Closing connection.\n");
            break;
        }
    }

    // 7. Cleanup
    closesocket(sockfd);
    WSACleanup();
    return 0;
}

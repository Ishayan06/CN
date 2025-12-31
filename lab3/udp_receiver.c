#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>   // Windows socket header

#pragma comment(lib, "ws2_32.lib")  // Link Winsock library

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
    struct sockaddr_in receiverAddr, senderAddr;
    int addr_size = sizeof(senderAddr);
    char buffer[BUFFER_SIZE];

    // 1. Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    // 2. Create socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // 3. Configure receiver address
    memset(&receiverAddr, 0, sizeof(receiverAddr));
    receiverAddr.sin_family = AF_INET;
    receiverAddr.sin_port = htons(receiver_port);
    receiverAddr.sin_addr.s_addr = inet_addr(receiver_ip);

    // 4. Bind
    if (bind(sockfd, (struct sockaddr*)&receiverAddr, sizeof(receiverAddr)) == SOCKET_ERROR) {
        printf("Bind failed: %d\n", WSAGetLastError());
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    printf("UDP Receiver started on %s:%d. Waiting for messages...\n", receiver_ip, receiver_port);

    while (1) {
        // 5. Receive message
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0,
                         (struct sockaddr*)&senderAddr, &addr_size);
        if (n == SOCKET_ERROR) {
            printf("recvfrom failed: %d\n", WSAGetLastError());
            break;
        }

        buffer[n] = '\0';
        printf("Sender: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0) {
            printf("Sender requested exit. Closing connection.\n");
            break;
        }

        // 6. Get reply from user
        printf("You: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';  // Remove newline

        // 7. Send reply to sender
        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr*)&senderAddr, addr_size);

        if (strcmp(buffer, "exit") == 0) {
            printf("Exiting...\n");
            break;
        }
    }

    // 8. Clean up
    closesocket(sockfd);
    WSACleanup();
    return 0;
}

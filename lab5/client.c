// client.c - TCP Client (Windows)
// Compile: gcc client.c -o client.exe -lws2_32
// Run:     .\client.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#define PORT 8080

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in serv_addr;
    char buffer[1024];
    char message[1024];

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed. Error Code : %d", WSAGetLastError());
        return 1;
    }

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Socket failed with error code : %d", WSAGetLastError());
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Connection Failed.\n");
        return 1;
    }

    printf("Connected to server. Type messages:\n");

    while (1) {
        printf("You: ");
        fgets(message, sizeof(message), stdin);
        send(sock, message, strlen(message), 0);

        int valread = recv(sock, buffer, sizeof(buffer), 0);
        if (valread <= 0) break;

        buffer[valread] = '\0';
        printf("Server: %s\n", buffer);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in server;
    char message[BUFFER_SIZE], server_reply[BUFFER_SIZE];
    int recv_size;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        puts("Connect failed");
        return 1;
    }

    puts("Connected to server. Type messages below:\n");

    while (1) {
        printf("You: ");
        fgets(message, BUFFER_SIZE, stdin);
        send(sock, message, strlen(message), 0);

        recv_size = recv(sock, server_reply, BUFFER_SIZE - 1, 0);
        if (recv_size <= 0) break;
        server_reply[recv_size] = '\0';
        printf("Server: %s", server_reply);
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}

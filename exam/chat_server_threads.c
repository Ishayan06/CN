#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <process.h>

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define BUFFER_SIZE 1024

unsigned __stdcall handle_client(void *socket_desc) {
    SOCKET clientSocket = *(SOCKET*)socket_desc;
    char buffer[BUFFER_SIZE];
    int bytesReceived;

    while ((bytesReceived = recv(clientSocket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytesReceived] = '\0';
        printf("Client: %s", buffer);
        send(clientSocket, buffer, strlen(buffer), 0);
    }

    printf("Client disconnected.\n");
    closesocket(clientSocket);
    free(socket_desc);
    _endthreadex(0);
    return 0;
}

int main() {
    WSADATA wsa;
    SOCKET serverSocket, clientSocket;
    struct sockaddr_in serverAddr, clientAddr;
    int clientLen = sizeof(clientAddr);

    WSAStartup(MAKEWORD(2, 2), &wsa);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientLen);
        printf("Client connected!\n");

        SOCKET *new_sock = malloc(sizeof(SOCKET));
        *new_sock = clientSocket;

        _beginthreadex(0, 0, handle_client, (void*)new_sock, 0, 0);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}

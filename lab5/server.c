// multi_client_server.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <windows.h>

#define PORT 8080
#define MAX_CLIENTS 10

SOCKET clients[MAX_CLIENTS];   // store connected clients
int client_count = 0;
CRITICAL_SECTION lock;         // for thread safety

typedef struct {
    SOCKET socket;
    int id;   // unique client ID
} ClientInfo;

DWORD WINAPI handle_client(void *arg) {
    ClientInfo *info = (ClientInfo *)arg;
    SOCKET client_socket = info->socket;
    int client_id = info->id;

    char buffer[1024];
    int bytes_read;

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        bytes_read = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_read <= 0) {
            printf("Client %d disconnected.\n", client_id);

            // remove client from list safely
            EnterCriticalSection(&lock);
            for (int i = 0; i < client_count; i++) {
                if (clients[i] == client_socket) {
                    for (int j = i; j < client_count - 1; j++) {
                        clients[j] = clients[j + 1];
                    }
                    client_count--;
                    break;
                }
            }
            LeaveCriticalSection(&lock);

            closesocket(client_socket);
            free(info);
            return 0;
        }

        buffer[bytes_read] = '\0';
        printf("Client %d says: %s\n", client_id, buffer);

        // broadcast message to all clients
        EnterCriticalSection(&lock);
        for (int i = 0; i < client_count; i++) {
            if (clients[i] != client_socket) {  // don’t send back to sender
                char msg[1100];
                sprintf(msg, "Client %d: %s", client_id, buffer);
                send(clients[i], msg, strlen(msg), 0);
            }
        }
        LeaveCriticalSection(&lock);
    }

    return 0;
}

int main() {
    WSADATA wsa;
    SOCKET server_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(client_addr);

    InitializeCriticalSection(&lock);

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed. Error Code : %d", WSAGetLastError());
        return 1;
    }

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        printf("Could not create socket : %d", WSAGetLastError());
        return 1;
    }

    // Prepare sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
        printf("Bind failed with error code : %d", WSAGetLastError());
        return 1;
    }

    // Listen
    listen(server_socket, 3);
    printf("Server listening on port %d...\n", PORT);

    while (1) {
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (new_socket == INVALID_SOCKET) {
            printf("accept failed: %d", WSAGetLastError());
            continue;
        }

        // add client to list
        EnterCriticalSection(&lock);
        if (client_count < MAX_CLIENTS) {
            clients[client_count++] = new_socket;

            ClientInfo *info = malloc(sizeof(ClientInfo));
            info->socket = new_socket;
            info->id = client_count;   // assign client number (1,2,3,...)

            printf("New client connected: Client %d\n", info->id);

            CreateThread(NULL, 0, handle_client, info, 0, NULL);
        } else {
            printf("Max clients reached. Rejecting new client.\n");
            closesocket(new_socket);
        }
        LeaveCriticalSection(&lock);
    }

    DeleteCriticalSection(&lock);
    closesocket(server_socket);
    WSACleanup();

    return 0;
}

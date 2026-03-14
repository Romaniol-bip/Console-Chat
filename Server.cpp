#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

// Global list of connected clients
std::vector<SOCKET> clients;
std::mutex clientsMutex;

// Function to handle a specific client
void handleClient(SOCKET clientSocket, int clientId) {
    char buffer[1024];
    std::string welcomeMsg = "Server: Welcome to the chat! You are client #" + std::to_string(clientId) + "\n";
    send(clientSocket, welcomeMsg.c_str(), welcomeMsg.length(), 0);

    while (true) {
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived <= 0) {
            std::cout << "Client #" << clientId << " disconnected." << std::endl;
            break;
        }

        buffer[bytesReceived] = '\0';
        std::string message(buffer);

        // Broadcast message to all clients
        std::string fullMsg = "Client #" + std::to_string(clientId) + ": " + message + "\n";
        
        std::lock_guard<std::mutex> lock(clientsMutex);
        for (SOCKET client : clients) {
            if (client != clientSocket) { // Don't send back to sender (optional, usually clients see their own msg locally)
                 send(client, fullMsg.c_str(), fullMsg.length(), 0);
            } else {
                 // Echo back to sender so they see it in their own console too
                 send(client, fullMsg.c_str(), fullMsg.length(), 0);
            }
        }
    }

    // Cleanup
    closesocket(clientSocket);
    std::lock_guard<std::mutex> lock(clientsMutex);
    for (auto it = clients.begin(); it != clients.end(); ++it) {
        if (*it == clientSocket) {
            clients.erase(it);
            break;
        }
    }
}

int main() {
    // Set console to UTF-8 for Russian support
    system("chcp 65001 > nul"); 
    
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed." << std::endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed." << std::endl;
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    serverAddr.sin_port = htons(54000);      // Port 54000

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed." << std::endl;
        return 1;
    }

    listen(serverSocket, SOMAXCONN);
    std::cout << "Server started. Listening on port 54000..." << std::endl;
    std::cout << "Waiting for connections..." << std::endl;

    int clientIdCounter = 1;

    while (true) {
        sockaddr_in clientAddr;
        int clientAddrSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);

        if (clientSocket != INVALID_SOCKET) {
            std::cout << "New connection accepted." << std::endl;
            std::lock_guard<std::mutex> lock(clientsMutex);
            clients.push_back(clientSocket);
            
            // Start a new thread for this client
            std::thread clientThread(handleClient, clientSocket, clientIdCounter++);
            clientThread.detach();
        }
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
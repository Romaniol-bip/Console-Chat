#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

SOCKET clientSocket;
bool isConnected = true;

// Thread function to receive messages from server
void receiveMessages() {
    char buffer[1024];
    while (isConnected) {
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived <= 0) {
            std::cout << "\nDisconnected from server." << std::endl;
            isConnected = false;
            break;
        }
        buffer[bytesReceived] = '\0';
        // Print message without newline because server adds it, 
        // but we need to ensure cursor moves to next line for input
        std::cout << "\r" << buffer << "> "; 
        std::cout.flush();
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

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed." << std::endl;
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(54000);
    // Connect to localhost (127.0.0.1). Change IP if connecting to remote server.
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    std::cout << "Connecting to server..." << std::endl;
    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Connection failed. Is the server running?" << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected! Type messages and press Enter." << std::endl;

    // Start receiver thread
    std::thread recvThread(receiveMessages);

    // Main loop for sending messages
    std::string message;
    while (isConnected) {
        std::getline(std::cin, message);
        if (message.empty()) continue;
        
        // Send message to server
        if (send(clientSocket, message.c_str(), message.length(), 0) == SOCKET_ERROR) {
            std::cerr << "Send failed." << std::endl;
            isConnected = false;
            break;
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
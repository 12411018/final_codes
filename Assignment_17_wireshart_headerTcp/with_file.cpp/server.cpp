
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // Listen for client
    listen(serverSocket, 1);

    cout << "Waiting for client..." << endl;

    // Accept client
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected!" << endl;

    // Receive HELLO
    char msg[6] = {0};
    recv(clientSocket, msg, 5, 0);

    cout << "Client says: " << msg << endl;

    // Send reply
    send(clientSocket, "HELLO", 5, 0);

    // Open file for writing
    ofstream file("received.txt", ios::binary);

    char buffer[1024];
    int bytes;

    // Receive file
    while ((bytes = recv(clientSocket, buffer, sizeof(buffer), 0)) > 0)
    {
        file.write(buffer, bytes);
    }

    cout << "File received successfully!" << endl;

    file.close();
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}

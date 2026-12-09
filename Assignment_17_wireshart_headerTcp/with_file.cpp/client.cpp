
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
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Connected to server!" << endl;

    // Send HELLO
    send(clientSocket, "HELLO", 5, 0);

    // Receive reply
    char msg[6] = {0};
    recv(clientSocket, msg, 5, 0);

    cout << "Server says: " << msg << endl;

    // Open file for reading
    ifstream file("input.txt", ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[1024];

    // Read and send file
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        send(clientSocket, buffer, file.gcount(), 0);
    }

    cout << "File sent successfully!" << endl;

    file.close();

    // Tell server that sending is complete
    shutdown(clientSocket, SD_SEND);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}

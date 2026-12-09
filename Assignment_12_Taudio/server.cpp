
#include <iostream>
#include <fstream>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create TCP socket
    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;  //INDOR_ANY allows the server to accept connections from any IP address

    // Bind socket with IP and port
    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // Wait for client
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    // Accept client connection
    SOCKET client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    // Receive file type
    char type[10] = {0};
    recv(client, type, sizeof(type), 0);

    // Create output file
    ofstream file;

    if (strcmp(type, "AUDIO") == 0)
    {
        file.open("received_audio.mp3", ios::binary);
        cout << "Receiving audio file..." << endl;
    }
    else
    {
        file.open("received_video.mp4", ios::binary);
        cout << "Receiving video file..." << endl;
    }

    // Create buffer
    char buffer[1024];

    int bytes;

    // Receive file data
    while ((bytes = recv(client, buffer, sizeof(buffer), 0)) > 0)
    {
        // Write received data into file
        file.write(buffer, bytes);
    }

    cout << "File received successfully!" << endl;

    file.close();

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}

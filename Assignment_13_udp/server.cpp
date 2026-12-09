
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdio>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")
#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Waiting for file..." << endl;

    // Receive sender address and file information
    sockaddr_in clientAddr;
    int clientLen = sizeof(clientAddr);

    char header[100] = {0};

    int n = recvfrom(server, header, sizeof(header) - 1, 0,
                     (sockaddr*)&clientAddr, &clientLen);

    if (n <= 0)
    {
        cout << "Header not received!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    header[n] = '\0';

    char type[20];
    long long fileSize;

    sscanf(header, "%19s %lld", type, &fileSize);

    // Create output file according to type
    ofstream file;

    if (strcmp(type, "SCRIPT") == 0)
        file.open("received_script.cpp", ios::binary);
    else if (strcmp(type, "TEXT") == 0)
        file.open("received_text.txt", ios::binary);
    else if (strcmp(type, "AUDIO") == 0)
        file.open("received_audio.mp3", ios::binary);
    else if (strcmp(type, "VIDEO") == 0)
        file.open("received_video.mp4", ios::binary);
    else
    {
        cout << "Invalid file type!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    if (!file)
    {
        cout << "Cannot create output file!" << endl;
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Receiving " << type << " file..." << endl;

    // Buffer to receive file data
    char buffer[1024];
    long long received = 0;

    // Receive file data
    while (received < fileSize)
    {
        int bytes = recvfrom(server, buffer, sizeof(buffer), 0,
                             (sockaddr*)&clientAddr, &clientLen);

        if (bytes <= 0)
        {
            cout << "Transfer incomplete or timed out!" << endl;
            break;
        }

        file.write(buffer, bytes);
        received += bytes;
    }

    if (received == fileSize)
        cout << "File received successfully!" << endl;

    file.close();
    closesocket(server);
    WSACleanup();

    return 0;
}

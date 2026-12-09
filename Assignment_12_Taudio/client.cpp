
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
    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(client, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Connected to server!" << endl;

    int choice;

    cout << "\n1. Audio File";
    cout << "\n2. Video File";
    cout << "\nEnter choice: ";
    cin >> choice;

    char type[10];
    char filename[100];

    // Select file type
    if (choice == 1)
    {
        strcpy(type, "AUDIO");
        cout << "Enter audio filename: ";
    }
    else if (choice == 2)
    {
        strcpy(type, "VIDEO");
        cout << "Enter video filename: ";
    }
    else
    {
        cout << "Invalid choice!" << endl;
        closesocket(client);
        WSACleanup();
        return 0;
    }

    cin >> filename;

    // Open file for reading
    ifstream file(filename, ios::binary);

    if (!file)
    {
        cout << "File not found!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    // Send file type
    send(client, type, strlen(type) + 1, 0);

    // Create buffer
    char buffer[1024];

    // Read and send file data
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        send(client, buffer, file.gcount(), 0);
    }

    cout << "File sent successfully!" << endl;

    file.close();

    // Tell server that file sending is complete
    shutdown(client, SD_SEND);

    closesocket(client);

    WSACleanup();

    return 0;
}

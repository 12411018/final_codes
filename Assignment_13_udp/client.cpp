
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
    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int choice;
    char type[20];
    char filename[100];

    cout << "\n1. Script File";
    cout << "\n2. Text File";
    cout << "\n3. Audio File";
    cout << "\n4. Video File";
    cout << "\nEnter choice: ";
    cin >> choice;

    // Select file type
    if (choice == 1)
    {
        strcpy(type, "SCRIPT");
        cout << "Enter script filename: ";
    }
    else if (choice == 2)
    {
        strcpy(type, "TEXT");
        cout << "Enter text filename: ";
    }
    else if (choice == 3)
    {
        strcpy(type, "AUDIO");
        cout << "Enter audio filename: ";
    }
    else if (choice == 4)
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

    // Find file size
    file.seekg(0, ios::end);
    long long fileSize = (long long)file.tellg();
    file.seekg(0, ios::beg);

    // Send file type and size first
    char header[100];
    sprintf(header, "%s %lld", type, fileSize);

    sendto(client, header, strlen(header) + 1, 0,
           (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Sending " << type << " file..." << endl;

    // Buffer to read file data
    char buffer[1024];

    // Read and send file in chunks
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0)
    {
        sendto(client, buffer, (int)file.gcount(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));
    }

    cout << "File sent!" << endl;

    file.close();
    closesocket(client);
    WSACleanup();

    return 0;
}
    
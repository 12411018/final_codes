
#include<iostream>
#include<string>
#include<winsock2.h>
using namespace std;

#define PORT 8080

#pragma comment(lib,"ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Create socket
    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    connect(client, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Connected to server!" << endl;

    // Send HELLO to server
    send(client, "HELLO", 5, 0);

    // Receive reply from server
    char msg[6] = {0};

    recv(client, msg, 5, 0);

    cout << "Server says: " << msg << endl;

    // Close socket
    closesocket(client);

    WSACleanup();

    return 0;
}

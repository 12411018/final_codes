
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr, clientAddr;

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "Server waiting..." << endl;

    int expected = 0;
    char buffer[1024];

    while (true)
    {
        int len = sizeof(clientAddr);

        int n = recvfrom(s, buffer, 1023, 0,
            (sockaddr*)&clientAddr, &len);

        if (n < 2)
            continue;

        buffer[n] = '\0';

        int seq = buffer[0] - '0';
        string msg = buffer + 2;

        if (seq == expected)
        {
            cout << "Received: " << msg << endl;
            cout << "Sequence Number: " << seq << endl;

            expected = 1 - expected;
        }
        else
        {
            cout << "Duplicate packet received" << endl;
        }

        string ack = "A" + to_string(seq);

        sendto(s, ack.c_str(), ack.length(), 0,
            (sockaddr*)&clientAddr, len);

        cout << "ACK sent: " << seq << endl;

        if (msg == "exit")
            break;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

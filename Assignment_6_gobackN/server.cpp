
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

    cout << "Server waiting for packets...\n";

    int expected = 0;
    bool dropPacketOnce = true;

    while (true)
    {
        char buffer[1024];

        int len = sizeof(clientAddr);

        int n = recvfrom(s, buffer, 1023, 0,
            (sockaddr*)&clientAddr, &len);

        if (n == SOCKET_ERROR)
            continue;

        buffer[n] = '\0';

        if (string(buffer) == "exit")
            break;

        int seq = stoi(buffer);

        // Simulate loss of packet 1 once
        if (seq == 1 && dropPacketOnce)
        {
            cout << "Packet 1 lost!\n";
            dropPacketOnce = false;
            continue;
        }

        if (seq == expected)
        {
            cout << "Received packet: " << seq << endl;
            expected++;
        }
        else
        {
            cout << "Out of order / duplicate packet: "
                 << seq << endl;
        }

        // Cumulative ACK
        string ack = "A" + to_string(expected - 1);

        sendto(s, ack.c_str(), ack.length(), 0,
            (sockaddr*)&clientAddr, len);

        cout << "Sent ACK: " << expected - 1 << endl;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}

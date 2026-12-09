
#include <iostream>
#include <winsock2.h>
#include <string>
#include <algorithm>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set 2-second timeout
    DWORD timeout = 2000;

    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
        (const char*)&timeout, sizeof(timeout));

    int total = 6;
    int windowSize = 3;
    int base = 0;

    bool acked[6] = {false};

    while (base < total)
    {
        int end = min(base + windowSize - 1, total - 1);

        int ackCount = 0;
        int windowCount = end - base + 1;

        while (ackCount < windowCount)
        {
            // Send only unacknowledged packets
            for (int i = base; i <= end; i++)
            {
                if (!acked[i])
                {
                    string packet = to_string(i);

                    sendto(s, packet.c_str(), packet.length(), 0,
                        (sockaddr*)&serverAddr,
                        sizeof(serverAddr));

                    cout << "Sent packet: " << i << endl;
                }
            }

            // Receive ACKs
            while (ackCount < windowCount)
            {
                char buffer[1024];
                sockaddr_in from;
                int len = sizeof(from);

                int n = recvfrom(s, buffer, 1023, 0,
                    (sockaddr*)&from, &len);

                if (n == SOCKET_ERROR)
                {
                    cout << "Timeout! Resending missing packets.\n";
                    break;
                }

                buffer[n] = '\0';

                if (buffer[0] == 'A')
                {
                    int ack = stoi(string(buffer + 1));

                    if (ack >= base && ack <= end
                        && !acked[ack])
                    {
                        acked[ack] = true;
                        ackCount++;

                        cout << "Received ACK: "
                             << ack << endl;
                    }
                }
            }
        }

        // Move to next window
        base = end + 1;
    }

    string exitMsg = "exit";

    sendto(s, exitMsg.c_str(), exitMsg.length(), 0,
        (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "\nAll packets sent successfully!\n";

    closesocket(s);
    WSACleanup();

    return 0;
}

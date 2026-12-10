
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

void receiveMsg(SOCKET s)
{
    char buffer[1024];
    sockaddr_in client;
    int len = sizeof(client);

    while (true)
    {
        int n = recvfrom(s, buffer, 1023, 0,
                         (sockaddr*)&client, &len);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "\nClient: " << buffer;
            cout << "\nYou: " << flush;
        }
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    cout << "UDP Server Started!" << endl;

    string ip;
    cout << "Enter client IP: ";
    cin >> ip;

    sockaddr_in client = {};
    client.sin_family = AF_INET;
    client.sin_port = htons(8081);
    client.sin_addr.s_addr = inet_addr(ip.c_str());

    cout << "Type exit to quit.\nYou: " << flush;

    thread t(receiveMsg, server);
    t.detach();

    string msg;

    cin.ignore();

    while (getline(cin, msg) && msg != "exit")
    {
        sendto(server, msg.c_str(), msg.length(), 0,
               (sockaddr*)&client, sizeof(client));

        cout << "You: " << flush;
    }

    closesocket(server);
    WSACleanup();

    return 0;
}

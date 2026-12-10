
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8081

void receiveMsg(SOCKET s)
{
    char buffer[1024];
    sockaddr_in server;
    int len = sizeof(server);

    while (true)
    {
        int n = recvfrom(s, buffer, 1023, 0,
                         (sockaddr*)&server, &len);

        if (n > 0)
        {
            buffer[n] = '\0';
            cout << "\nServer: " << buffer;
            cout << "\nYou: " << flush;
        }
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(client, (sockaddr*)&addr, sizeof(addr));

    string ip;
    cout << "Enter server IP: ";
    cin >> ip;

    sockaddr_in server = {};
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr(ip.c_str());

    cout << "UDP Client Started!" << endl;
    cout << "Type exit to quit.\nYou: " << flush;

    thread t(receiveMsg, client);
    t.detach();

    string msg;
    cin.ignore();

    while (getline(cin, msg) && msg != "exit")
    {
        sendto(client, msg.c_str(), msg.length(), 0,
               (sockaddr*)&server, sizeof(server));

        cout << "You: " << flush;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}

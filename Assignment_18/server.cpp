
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
        int bytes;

        while ((bytes = recv(s, buffer, 1023, 0)) > 0)
        {
            buffer[bytes] = '\0';
            cout << "\nPeer: " << buffer;
            cout << "\nYou: " << flush;
        }
    }

    int main()
    {
        WSADATA wsa;
        WSAStartup(MAKEWORD(2, 2), &wsa);

        SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

        sockaddr_in addr = {};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(PORT);
        addr.sin_addr.s_addr = INADDR_ANY;

        bind(server, (sockaddr*)&addr, sizeof(addr));
        listen(server, 3);

        cout << "Waiting for client..." << endl;

        SOCKET client = accept(server, NULL, NULL);

        cout << "Client connected!" << endl;
        cout << "Type exit to quit.\nYou: " << flush;

        thread t(receiveMsg, client);
        t.detach();

        string msg;

        while (getline(cin, msg) && msg != "exit")
        {
            msg += "\n";
            send(client, msg.c_str(), msg.length(), 0);
            cout << "You: " << flush;
        }

        shutdown(client, SD_SEND);
        closesocket(client);
        closesocket(server);

        WSACleanup();

        return 0;
    }

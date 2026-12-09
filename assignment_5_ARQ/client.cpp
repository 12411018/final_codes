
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

        sockaddr_in serverAddr;

        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(PORT);
        serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

        int seq = 0;
        string msg;

        while (true)
        {
            cout << "\nEnter message: ";
            getline(cin, msg);

            string packet = to_string(seq) + "|" + msg;

            bool received = false;

            while (!received)
            {
                sendto(s, packet.c_str(), packet.length(), 0,
                    (sockaddr*)&serverAddr, sizeof(serverAddr));

                cout << "Sent: " << packet << endl;

                fd_set set;
                FD_ZERO(&set);
                FD_SET(s, &set);

                timeval timeout;
                timeout.tv_sec = 2;
                timeout.tv_usec = 0;

                int result = select(0, &set, NULL, NULL, &timeout);

                if (result > 0)
                {
                    char buffer[1024];

                    int n = recv(s, buffer, 1023, 0);
                    buffer[n] = '\0';

                    if (buffer[0] == 'A' &&
                        buffer[1] == ('0' + seq))
                    {
                        cout << "ACK received: " << seq << endl;
                        received = true;
                    }
                }
                else
                {
                    cout << "Timeout! Resending packet..." << endl;
                }
            }

            seq = 1 - seq;

            if (msg == "exit")
                break;
        }

        closesocket(s);
        WSACleanup();

        return 0;
    }

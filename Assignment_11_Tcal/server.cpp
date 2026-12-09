
#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    // Server address
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

    // Listen
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    // Accept client
    SOCKET client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    // Receive request
    char msg[100] = {0};
    int bytes = recv(client, msg, 99, 0);

    if (bytes > 0)
    {
        msg[bytes] = '\0';

        char type;
        int op;
        double a, b, result = 0;

        char response[100];

        // Arithmetic calculator
        if (msg[0] == 'A')
        {
            sscanf(msg, "A %d %lf %lf", &op, &a, &b);
            
            //sscanf is used to parse the received message and extract the operation and operands. The format specifier %d is used for the operation, and %lf is used for the two operands.

            switch (op)
            {
                case 1: result = a + b; break;
                case 2: result = a - b; break;
                case 3: result = a * b; break;

                case 4:
                    if (b == 0)
                    {
                        strcpy(response, "Cannot divide by zero");
                        break;
                    }
                    result = a / b;
                    break;
            }

            if (!(op == 4 && b == 0))
                sprintf(response, "%.4f", result);
        }

        // Trigonometry calculator
        else if (msg[0] == 'T')
        {
            sscanf(msg, "T %d %lf", &op, &a);

            // Convert degrees into radians
            double rad = a * 3.14159265 / 180.0;

            switch (op)
            {
                case 1: result = sin(rad); break;
                case 2: result = cos(rad); break;

                case 3:
                    if (fabs(cos(rad)) < 0.000001)
                    {
                        strcpy(response, "Tangent is undefined");
                        break;
                    }
                    result = tan(rad);
                    break;
            }

            if (!(op == 3 && fabs(cos(rad)) < 0.000001))
                sprintf(response, "%.4f", result);
        }

        cout << "Result: " << response << endl;

        // Send result to client
        send(client, response, strlen(response), 0);
    }

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}

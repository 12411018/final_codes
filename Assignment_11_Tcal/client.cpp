
#include <iostream>
#include <cstdio>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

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

    int choice, op;
    double a, b;

    char msg[100];

    cout << "\n1. Arithmetic Calculator";
    cout << "\n2. Trigonometry Calculator";
    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        cout << "\n1. Addition";
        cout << "\n2. Subtraction";
        cout << "\n3. Multiplication";
        cout << "\n4. Division";

        cout << "\nEnter operation: ";
        cin >> op;

        cout << "Enter two numbers: ";
        cin >> a >> b;

        // Prepare arithmetic request
        sprintf(msg, "A %d %lf %lf", op, a, b);
    }
    else if (choice == 2)
    {
        cout << "\n1. Sin";
        cout << "\n2. Cos";
        cout << "\n3. Tan";

        cout << "\nEnter operation: ";
        cin >> op;

        cout << "Enter angle in degrees: ";
        cin >> a;

        // Prepare trigonometry request
        sprintf(msg, "T %d %lf", op, a); 
        // spruntf is used to format the string and store it in msg. The format specifier %d is used for the operation, and %lf is used for the angle in degrees.
    }
    else
    {
        cout << "Invalid choice!" << endl;
        closesocket(client);
        WSACleanup();
        return 0;
    }

    // Send request to server
    send(client, msg, strlen(msg), 0);

    // Receive result
    char result[100] = {0};

    int bytes = recv(client, result, 99, 0);

    if (bytes > 0)
    {
        result[bytes] = '\0';
        cout << "\nResult from server: " << result << endl;
    }

    closesocket(client);

    WSACleanup();

    return 0;
}

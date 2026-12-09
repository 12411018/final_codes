
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;
    char input[100];

    cout << "1. Domain Name to IP Address";
    cout << "\n2. IP Address to Domain Name";
    cout << "\nEnter choice: ";
    cin >> choice;

    cout << "Enter domain/IP: ";
    cin >> input;

    if (choice == 1)
    {
        // Forward DNS Lookup
        hostent *host = gethostbyname(input);

        if (host == NULL)
        {
            cout << "Domain not found!";
        }
        else
        {
            in_addr addr;
            addr = *(in_addr*)host->h_addr_list[0];

            cout << "IP Address: " << inet_ntoa(addr);
        }
    }
    else if (choice == 2)
    {
        // Reverse DNS Lookup
     in_addr addr;
     addr.s_addr = inet_addr(input);

        hostent *host = gethostbyaddr(
            (char*)&addr, sizeof(addr), AF_INET
        );

        if (host == NULL)
        {
            cout << "Domain name not found!";
        }
        else
        {
            cout << "Domain Name: " << host->h_name;
        }
    }
    else
    {
        cout << "Invalid choice!";
    }

    WSACleanup();
    return 0;
}

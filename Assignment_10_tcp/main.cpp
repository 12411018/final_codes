#include<iostream>
#include<string>
#include<winsock2.h>
using namespace std;

#define PORT 8080

#pragma comment(lib,"ws2_32.lib")

int main(){
    WSADATA wsa;    // it is for initializing winsock
    WSAStartup(MAKEWORD(2,2), &wsa); //it initializes winsock library

    //create socket 
    SOCKET server=socket(AF_INET,SOCK_STREAM,0);  // IT IS FOR TCP SOCKET 

    //server address
    sockaddr_in serverAddr;

    serverAddr.sin_family=AF_INET;
    serverAddr.sin_port=htons(PORT);    
    serverAddr.sin_addr.s_addr = INADDR_ANY;


//   bind 

  bind(server, (sockaddr*)&serverAddr, sizeof(serverAddr));

  // what bing funnction does 
  //bind function binds the socket to the address and port number specified in the sockaddr structure. It associates the socket with a specific local address and port, allowing it to listen for incoming connections on that address and port.

  listen(server, 1);

     cout << "Waiting for client..." << endl;

     //accept connection from client
     SOCKET client =accept(server, NULL, NULL);
     

    cout << "Client connected!" << endl;



    //recv hello from client 
        char msg[6] = {0};
    recv(client, msg, 5, 0);
    cout << "Client says: " << msg << endl;

   send(client,"HELLO",5,0);


 
    closesocket(client);
    closesocket(server);

    WSACleanup();

}
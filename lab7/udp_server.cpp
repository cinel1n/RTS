#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

using namespace std;

const int PORT = 54000;
const int TIMEOUT_SECONDS = 30;   

int main()
{
    // udp сокет
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1)
    {
        cerr << "Can't create a socket! Quitting" << endl;
        return 1;
    }

    // сокет к порту
    sockaddr_in serverHint;
    memset(&serverHint, 0, sizeof(serverHint));
    serverHint.sin_family = AF_INET;
    serverHint.sin_port = htons(PORT);
    serverHint.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&serverHint, sizeof(serverHint)) == -1)
    {
        cerr << "Can't bind socket! Quitting" << endl;
        close(sock);
        return 1;
    }

    timeval tv;
    tv.tv_sec = TIMEOUT_SECONDS;
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    sockaddr_in client;
    socklen_t clientLength;
    char buf[1024];

    cout << "UDP server started on port " << PORT << endl;

    while (true)
    {
        memset(buf, 0, sizeof(buf));
        memset(&client, 0, sizeof(client));
        clientLength = sizeof(client);

        int bytesIn = recvfrom(sock, buf, sizeof(buf) - 1, 0, (sockaddr*)&client, &clientLength);
        if (bytesIn == -1)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                cout << "No messages for " << TIMEOUT_SECONDS << " seconds. Quitting" << endl;
            else
                cerr << "Error receiving from client. Quitting" << endl;
            break;
        }

        char clientIp[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client.sin_addr, clientIp, INET_ADDRSTRLEN);
        string message(buf, bytesIn);
        cout << "Message from " << clientIp << ":" << ntohs(client.sin_port) << " : " << message << endl;

        if (message == "exit")
        {
            cout << "Exit command received. Quitting" << endl;
            break;
        }
    }

    close(sock);
}

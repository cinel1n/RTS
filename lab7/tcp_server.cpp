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

    int listening = socket(AF_INET, SOCK_STREAM, 0);
    if (listening == -1)
    {
        cerr << "Can't create a socket! Quitting" << endl;
        return 1;
    }

    // чтобы порт можно было сразу использовать после перезапуска сервера
    int yes = 1;
    setsockopt(listening, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    sockaddr_in hint;
    memset(&hint, 0, sizeof(hint));
    hint.sin_family = AF_INET;
    hint.sin_port = htons(PORT);
    hint.sin_addr.s_addr = INADDR_ANY;

    if (bind(listening, (sockaddr*)&hint, sizeof(hint)) == -1)
    {
        cerr << "Can't bind socket! Quitting" << endl;
        close(listening);
        return 1;
    }
    listen(listening, SOMAXCONN);

    cout << "TCP server started on port " << PORT << endl;

    //  ожидание подключения клиента
    sockaddr_in client;
    socklen_t clientSize = sizeof(client);
    int clientSocket = accept(listening, (sockaddr*)&client, &clientSize);
    if (clientSocket == -1)
    {
        cerr << "Can't accept client! Quitting" << endl;
        close(listening);
        return 1;
    }

    char host[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client.sin_addr, host, INET_ADDRSTRLEN);
    cout << host << " connected on port " << ntohs(client.sin_port) << endl;

    close(listening);

    timeval tv;
    tv.tv_sec = TIMEOUT_SECONDS;
    tv.tv_usec = 0;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    char buf[4096];
    while (true)
    {
        memset(buf, 0, sizeof(buf));
        int bytesReceived = recv(clientSocket, buf, sizeof(buf) - 1, 0);

        if (bytesReceived == -1)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                cout << "No messages for " << TIMEOUT_SECONDS << " seconds. Quitting" << endl;
            else
                cerr << "Error in recv(). Quitting" << endl;
            break;
        }
        if (bytesReceived == 0)
        {
            cout << "Client disconnected" << endl;
            break;
        }

        string message(buf, bytesReceived);
        cout << "Message: " << message << endl;


        if (message == "exit")
        {
            cout << "Exit command received. Quitting" << endl;
            break;
        }
        send(clientSocket, buf, bytesReceived, MSG_NOSIGNAL);
    }

    close(clientSocket);
}

#include <arpa/inet.h>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

int main()
{
    string ipAddress = "127.0.0.1";
    int port = 54000;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
    {
        cerr << "Can't create socket" << endl;
        return 1;
    }

    sockaddr_in hint;
    memset(&hint, 0, sizeof(hint));
    hint.sin_family = AF_INET;
    hint.sin_port = htons(port);
    inet_pton(AF_INET, ipAddress.c_str(), &hint.sin_addr);

    // подключаемся к серверу
    if (connect(sock, (sockaddr*)&hint, sizeof(hint)) == -1)
    {
        cerr << "Can't connect to server" << endl;
        close(sock);
        return 1;
    }

    char buf[4096];
    string userInput;
    while (true)
    {
        cout << "> ";
        if (!getline(cin, userInput))   // Ctrl+D - выход
            break;
        if (userInput.empty())
            continue;

        // отправка текста
        int sendResult = send(sock, userInput.c_str(), userInput.size(), MSG_NOSIGNAL);
        if (sendResult == -1)
        {
            cerr << "Send failed" << endl;
            break;
        }

        if (userInput == "exit")
            break;

        // жлдем ответ от сервера
        memset(buf, 0, sizeof(buf));
        int bytesReceived = recv(sock, buf, sizeof(buf) - 1, 0);
        if (bytesReceived > 0)
            cout << "SERVER> " << string(buf, bytesReceived) << endl;
        else
        {
            cout << "Server closed the connection" << endl;
            break;
        }
    }

    close(sock);
}

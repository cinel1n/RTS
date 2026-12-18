#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

const string SERVER_IP = "127.0.0.1";
const int PORT = 54000;

int main()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1)
    {
        cerr << "Can't create a socket! Quitting" << endl;
        return 1;
    }

    // адрес сервера
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP.c_str(), &server.sin_addr);

    string message;
    while (true)
    {
        message.clear();
        cout << "> ";
        if (!getline(cin, message))   // сtrl D  выход
            break;
        if (message.empty())
            continue;

        // отправка данных
        int sendOk = sendto(sock, message.c_str(), message.size(), 0, (sockaddr*)&server, sizeof(server));

        if (sendOk == -1)
        {
            cerr << "Send failed" << endl;
            break;
        }

        if (message == "exit")
            break;
    }

    close(sock);
}

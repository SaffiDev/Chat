#include "common.h"
#include <thread>
using namespace std;

int main() {
    setupRussian();
    string ip = "10.1.50.103";
    cout << "Подключение к " << ip << ":" << PORT << "...\n";

    WSADATA wsa; WSAStartup(MAKEWORD(2,2), &wsa);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in serv{AF_INET, htons(PORT)};
    inet_pton(AF_INET, ip.c_str(), &serv.sin_addr);

    if (connect(sock, (sockaddr*)&serv, sizeof(serv)) == SOCKET_ERROR) {
        cerr << "Нет соединения с сервером\n";
        system("pause");
        return 1;
    }

    cout << "Подключено! Пишите сообщения. /exit — выход\n\n";

    thread recvThread([sock]() {
        while (true) {
            string msg = recvMsg(sock);
            if (msg.empty() || msg == "/exit") {
                cout << "\n Сервер отключился\n";
                closesocket(sock);
                WSACleanup();
                exit(0);
            }
            cout << "\nСервер: " << msg << "\nВы: ";
            cout.flush();
        }
    });

    string input;
    cout << "Вы: ";
    while (getline(cin, input)) {
        if (input == "/exit") {
            sendMsg(sock, "/exit");
            break;
        }
        if (!input.empty())
            sendMsg(sock, input);
        cout << "Вы: ";
    }

    recvThread.join();
    closesocket(sock);
    WSACleanup();
    system("pause");
}
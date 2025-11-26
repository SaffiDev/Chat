#include "common.h"
#include <thread>
#include <cstdlib>
using namespace std;

int main() {
    setupRussian();
    cout << "Сервер запущен. Ожидание клиента на порту " << PORT << "...\n";

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        cerr << "WSAStartup failed: " << WSAGetLastError() << '\n';
        return 1;
    }

    SOCKET listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        cerr << "socket() failed: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cerr << "bind() failed: " << WSAGetLastError() << '\n';
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    if (listen(listenSock, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "listen() failed: " << WSAGetLastError() << '\n';
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }

    cout << "Ожидание подключения...\n";
    SOCKET client = accept(listenSock, nullptr, nullptr);
    if (client == INVALID_SOCKET) {
        cerr << "accept() failed: " << WSAGetLastError() << '\n';
        closesocket(listenSock);
        WSACleanup();
        return 1;
    }
    closesocket(listenSock);  // больше не нужен
    cout << "Клиент подключён! Чат начат. Для выхода введите: /exit\n\n";

    // Поток приёма сообщений
    thread recvThread([client]() {
        while (true) {
            string msg = recvMsg(client);
            if (msg.empty()) {
                cout << "\n=== Клиент отключился (соединение разорвано) ===\n";
                closesocket(client);
                exit(0);
            }
            if (msg == "/exit") {
                cout << "\n=== Клиент вышел из чата ===\n";
                closesocket(client);
                exit(0);
            }

            cout << "\nКлиент: " << msg << "\nВы: ";
            cout.flush();
        }
    });

    string input;
    cout << "Вы: ";
    while (getline(cin, input)) {
        if (input == "/exit") {
            (void)sendMsg(client, "/exit");  // подавляем предупреждение
            break;
        }
        if (!input.empty()) {
            if (!sendMsg(client, input)) {   // проверяем результат!
                cout << "\nОшибка отправки сообщения. Клиент, вероятно, отключился.\n";
                break;
            }
        }
        cout << "Вы: ";
    }

    // Нормальное завершение
    recvThread.join();
    closesocket(client);
    WSACleanup();
    cout << "Сервер завершил работу.\n";
    system("pause");
    return 0;
}
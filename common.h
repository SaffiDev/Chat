#pragma once
#include <iostream>
#include <string>
#include <winsock2.h>
#include <cstdint>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")

const int PORT = 20000;

inline bool sendMsg(SOCKET s, const std::string& msg) {
    uint32_t len = htonl(static_cast<uint32_t>(msg.size()));
    if (send(s, reinterpret_cast<char*>(&len), 4, 0) != 4) return false;
    if (msg.empty()) return true;
    return send(s, msg.c_str(), static_cast<int>(msg.size()), 0) != SOCKET_ERROR;
}

inline std::string recvMsg(SOCKET s) {
    uint32_t len_net;
    if (recv(s, reinterpret_cast<char*>(&len_net), 4, 0) != 4)
        return "";

    uint32_t len = ntohl(len_net);
    if (len == 0) return "";
    if (len > 1024*64) return "";
    std::string result;
    result.reserve(len);
    char buf[4096];
    int toRead = static_cast<int>(len);

    while (toRead > 0) {
        int bytes = recv(s, buf, std::min(toRead, 4096), 0);
        if (bytes <= 0) return "";
        result.append(buf, bytes);
        toRead -= bytes;
    }
    return result;
}

inline void setupRussian() {
    system("chcp 65001 > nul");
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "ru_RU.UTF-8");
}
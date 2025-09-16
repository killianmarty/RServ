#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>


inline int get_available_port() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) return -1;

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = 0;

    if(bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }

    socklen_t len = sizeof(addr);
    if(getsockname(sock, (struct sockaddr*)&addr, &len) < 0) {
        close(sock);
        return -1;
    }

    int port = ntohs(addr.sin_port);
    close(sock);
    return port;
}

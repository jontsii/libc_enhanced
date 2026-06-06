#include "include/libc_enhanced.h"
#include "include/error_lib.h"
#include "include/networking_lib.h"
#include <string.h>

#ifdef _WIN32
#include <WinSock2.h>
#include <WS2tcpip.h>

WSADATA wsa;

EXPORT void init() {
    if(WSAStartup(MAKEWORD(2, 2), &wsa)) {
        create_error(SYSCALL_FAILURE, "In function init, WSAStartup failed", NULL);
    }
    return;
}

EXPORT address_t create_addr(char *ip, int port, protocol_t p) {
    address_t addr = {ip, port, NULL, p};
    if (p == PROTOCOL_UDP) {
        addr.fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    }
    else {
        addr.fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    }
    if (addr.fd == INVALID_SOCKET) {
        create_error(SYSCALL_FAILURE, "In function create_socket, socket was invalid", NULL);
    }
}

EXPORT void addr_connect(address_t addr) {
    struct sockaddr_in _addr;
    _addr.sin_family = AF_INET;
    _addr.sin_port = htons(addr.port);
    inet_pton(AF_INET, addr.ip, &_addr.sin_addr);

    if (connect(addr.fd, (struct sockaddr*)&_addr, sizeof(_addr) == SOCKET_ERROR)) {
        create_error(SYSCALL_FAILURE, "in function addr_connect, function connect failed", NULL);
    }
}

EXPORT void addr_bind(int sock, int port) {
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.S_un.S_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0) {
        create_error(SYSCALL_FAILURE, "In function addr_bind, function bind failed", NULL);
    }
}

EXPORT int addr_listen(int sock) {
    return listen(sock, SOMAXCONN);
}

EXPORT void addr_receive(int sock, char *buff) {
    SOCKET client;
    client = accept(sock, NULL, NULL);
    
    if (client == INVALID_SOCKET) {
        create_error(SYSCALL_FAILURE, "In function addr_listen, initializing client failed", NULL);
    }

    recv(sock, buff, strlen(buff), 0);

    return;
}

EXPORT void addr_send(char *msg, address_t addr) {
    send(addr.fd, msg, strlen(msg), 0);
}

EXPORT void close_sock(int sock) {
    closesocket(sock);
}

EXPORT void net_close() {
    WSACleanup();
}

#else

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

EXPORT address_t create_addr(char *ip, int port, protocol_t p) {
    address_t addr = {ip, port, NULL, p};
    if (p == PROTOCOL_UDP) {
        addr.fd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    }
    else {
        addr.fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    }
    if (addr.fd == INVALID_SOCKET) {
        create_error(SYSCALL_FAILURE, "In function create_socket, socket was invalid", NULL);
    }
}

EXPORT void addr_connect(address_t addr) {
    struct sockaddr_in _addr;
    _addr.sin_family = AF_INET;
    _addr.sin_port = htons(addr.port);
    inet_pton(AF_INET, addr.ip, &_addr.sin_addr);

    if (connect(addr.fd, (struct sockaddr*)&_addr, sizeof(_addr) == -1)) {
        create_error(SYSCALL_FAILURE, "in function addr_connect, function connect failed", NULL);
    }
}

EXPORT void addr_bind(int sock, int port) {
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) != 0) {
        create_error(SYSCALL_FAILURE, "In function addr_bind, function bind failed", NULL);
    }
}

EXPORT int addr_listen(int sock) {
    return listen(sock, SOMAXCONN);
}

EXPORT void addr_receive(int sock, char *buff) {
    SOCKET client;
    client = accept(sock, NULL, NULL);
    
    if (client == -1) {
        create_error(SYSCALL_FAILURE, "In function addr_listen, initializing client failed", NULL);
    }

    recv(sock, buff, strlen(buff), 0);

    return;
}

EXPORT void addr_send(char *msg, address_t addr) {
    send(addr.fd, msg, strlen(msg), 0);
}

EXPORT void close_sock(int sock) {
    close(sock);
}

EXPORT void net_close() {
}

EXPORT void init() {
}

#endif
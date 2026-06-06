#ifndef NETWORKINGLIB_H
#define NETWORKINFLIB_H

typedef unsigned long int SOCKET;

typedef enum {PROTOCOL_UDP, PROTOCOL_TCP} protocol_t;

typedef struct {char ip[46];
                int port;
                #ifdef _WIN32
                SOCKET fd;
                #else
                int fd;
                #endif
                protocol_t p;
                } address_t;

void init();
address_t create_addr(char *ip, int port, protocol_t p);
void addr_connect(address_t addr);
void addr_listen(int sock);
void addr_receive(int sock, char *buff);
void addr_send(char *msg, address_t addr);
void close_sock(int sock);
void net_close();

#endif
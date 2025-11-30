// create socket w/ socket() sys call
// bind soccket to address using bind() sys call. For server socket on Internet, address consists of port # on host machine
// listen for connectoins w/ listen() sys call
// accept connection w/ accept() sys call. Call typically blocks until a client connects w/server
// send & receive data

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#define PORT 8080

int main(int argc, char *argv[]) {
    int server_fd; // socket file descriptor - represents endpoint of communication
    struct sockaddr_in server_addr;

    // create the socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0); // init socket for server app

    // config socket
    server_addr.sin_family = AF_INET; // specifies address family (ex: IPv4, IPv6)
    server_addr.sin_addr.s_addr = INADDR_ANY; // listen to all available network interfaces
    server_addr.sin_port = htons(PORT); // port # which server will listen for incoming connections

    // bind socket to port
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // listen for connections
    listen(server_fd, 5);

    return 0;
}
// create socket w/ socket() sys call
// bind soccket to address using bind() sys call. For server socket on Internet, address consists of port # on host machine
// listen for connectoins w/ listen() sys call
// accept connection w/ accept() sys call. Call typically blocks until a client connects w/server
// send & receive data

// In Unix sockets, header <netinet/in.h> defines a struct type sockaddr_in
// struct sockaddr_in {
//     short            sin_family;   // e.g. AF_INET, AF_INET6
//     unsigned short   sin_port;     // e.g. htons(3490)
//     struct in_addr   sin_addr;     // see struct in_addr, below
//     char             sin_zero[8];  // zero this if you want to
// };

// struct in_addr {
//     unsigned long s_addr;          // load with inet_pton()
// };


#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#define PORT 8080

int main(int argc, char *argv[]) {
    int server_fd;
    struct sockaddr_in server_addr;

    // create the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // config socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT); 


    printf("Hello World from Server!\n");
    return 0;
}
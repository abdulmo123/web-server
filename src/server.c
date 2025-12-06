// create socket w/ socket() sys call
// bind soccket to address using bind() sys call. For server socket on Internet, address consists of port # on host machine
// listen for connectoins w/ listen() sys call
// accept connection w/ accept() sys call. Call typically blocks until a client connects w/server
// send & receive data

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    char server_msg[256] = "You have reached the server!";
    int server_fd, client_fd; // socket file descriptor - represents endpoint of communication
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // create server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0); // init socket for server app

    // config socket
    server_addr.sin_family = AF_INET; // specifies address family (ex: IPv4, IPv6)
    server_addr.sin_addr.s_addr = INADDR_ANY; // listen to all available network interfaces
    server_addr.sin_port = htons(PORT); // port # which server will listen for incoming connections

    // bind socket to port
    bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // listen for connections
    listen(server_fd, 5); // 5 = max len for socket grow

    printf("Listening on port %d ...\n", PORT);

    while (1) {
        // accept incoming client connections
        client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
        
        // store request data
        char buffer[BUFFER_SIZE];

        // receive data from the client and store in buffer
        recv(client_fd, &buffer, sizeof(buffer) - 1, 0);

        char method[8];
        char path[1024];
        char body[1024];

        printf("Buffer =\n%s\n", buffer);

        // sample of what is stored in buffer after receiving data from client
            // GET /test HTTP/1.1
            // Host: localhost:8080
            // User-Agent: curl/8.5.0
            // Accept: */*
            
        // extract method and path strings from buffer separated by whitespace
        // so method and path would have something like ...
            // 1. method = GET 
            // 2. path = /
        sscanf(buffer, "%s %s", method, path);

        // format and store 'path' to the body array buffer
        snprintf(body, sizeof(body), "Requested path: %s\n", path);

        // build response to return to client
        char response[2048]; 

        // format and store response to response array buffer (including the path)
        snprintf(response, sizeof(response), 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/plain\r\n"
            "Content-Length: %zu\r\n"
            "\r\n"
            "%s\r\n", 
            strlen(body), body);

        // send message to client
        send(client_fd, &response, sizeof(response), 0);

        // close client connection
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
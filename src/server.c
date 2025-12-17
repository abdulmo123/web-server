#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <dirent.h>
#include <pthread.h>

#define PORT 8082
#define BUFFER_SIZE 4096

void *handle_client(void *arg) {
    int client_fd = *((int *) arg);

    // store request data
    char buffer[BUFFER_SIZE];

    // receive data from the client and store in buffer
    recv(client_fd, &buffer, sizeof(buffer) - 1, 0);

    char method[8];
    char path[1024];
    char body[1024];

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

    DIR *dp = opendir("../www");
    struct dirent *ep;
    FILE *fp;
    char *filename = "";
    char *filepath = "";
    char contents[512];

    printf("strlen(path) = {%ld}\n", strlen(path));
    // if path just is '/' then i need file to be "index.html" by default
    // path + 1 will give me file name ...

    if (strlen(path) <= 1) {
        filename = "index.html";
    }
    else {
        filename = path + 1;
    }

    printf("Filename = {%s}\n", filename);

    // build response to return to client
    char response[2048]; 
    
    if (dp != NULL) {
        while ((ep = readdir(dp)) != NULL) {
            if (strcmp(ep->d_name, filename) == 0) {
                // printf("%s\n", ep->d_name);
                chdir("../www");
                char cwd[512];
                getcwd(cwd, sizeof(cwd));
                strcat(cwd, "/");
                strcat(cwd, filename);
                filepath = cwd;
                printf("%s\n", cwd);
            } 
        }
        
        fp = fopen(filepath, "r");
        if (fp == NULL) {
            snprintf(response, sizeof(response),
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Length: 0\r\n"
            // "Connection: close\r\n"
            "\r\n"
            );
        }
        
        else {
            while (fgets(contents, sizeof(contents), fp)) {
                // printf("%s\n", contents);
                strcat(body, contents);
            }

            // format and store response to response array buffer (including the path)
            snprintf(response, sizeof(response), 
            "HTTP/1.1 200 OK\r\n"
            // "Content-Type: text/plain\r\n"
            "Content-Length: %zu\r\n"
            "\r\n"
            "%s\r\n", 
            strlen(body), 
            body);
        }

        (void) closedir(dp);
    }

    // send message to client
    send(client_fd, &response, sizeof(response), 0);

    // close client connection
    close(client_fd);

    // clear arrays
    memset(contents, 0, sizeof contents);
    memset(body, 0, sizeof body);
    memset(response, 0, sizeof response);
    memset(path, 0, sizeof path);
    memset(method, 0, sizeof method);
}

int main(int argc, char *argv[]) {
    char server_msg[256] = "You have reached the server!";
    int server_fd; // socket file descriptor - represents endpoint of communication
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
        int *client_fd = malloc(sizeof(int));
        // accept incoming client connections
        *client_fd = accept(server_fd, (struct sockaddr *) &client_addr, &client_addr_len);
        
        // create thread to handle multiple client connections
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, client_fd);
        pthread_detach(thread);

    }

    close(server_fd);
    return 0;
}
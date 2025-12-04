// create socket w/ socket() sys call
// connect socket to address of server using connect() sys call
// send & receive data using read() and write() sys calls

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define PORT 8080

int main(int argc, char *argv[]) {
	int client_fd;
	struct sockaddr_in client_addr;

	// create client socket
	client_fd = socket(AF_INET, SOCK_STREAM, 0);

	// specify addr for server socket
	struct sockaddr_in server_addr;
	server_addr.sin_family = AF_INET;
	server_addr.sin_addr.s_addr = INADDR_ANY;
	server_addr.sin_port = htons(PORT);

	// connect to server socket
	int connection_status = connect(client_fd, (struct sockaddr *) &server_addr, sizeof(server_addr));
	if (connection_status < 0) {
		printf("Couldn't connect to server socket.\n");
		return -1;
	}

	// receive data from server
	char server_response[256];
	recv(client_fd, &server_response, sizeof(server_response), 0);

	// print out server's response
	printf("The sent data: %s\n", server_response);

	// close socket
	close(client_fd);
	return 0;
}
// create socket w/ socket() sys call
// connect socket to address of server using connect() sys call
// send & receive data using read() and write() sys calls

#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>

int main(int argc, char *argv[]) {
	printf("Hello World from Client!\n");
	return 0;
}
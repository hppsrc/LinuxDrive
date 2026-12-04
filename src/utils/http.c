#include "http.h"

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include "define.h"
#include "log.h"

// int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

int http_create_server_socket(void)
{
	int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (clientSocket < 0)
	{
		log_error("Error creating socket", errno);
		return -1;
	}

	struct sockaddr_in serverAddress;
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	serverAddress.sin_port = htons(PORT);

	if (bind(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
	{
		log_error("Error binding socket", errno);
		close(clientSocket);
		return -1;
	}

	if (listen(clientSocket, 10) < 0)
	{
		log_error("Error listening on socket", errno);
		close(clientSocket);
		return -1;
	}

	return clientSocket;
}
#include "http.h"

#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <curl/curl.h>

#include "define.h"
#include "log.h"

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

// ! AI assited by Claude Sonnet 5.5 Low
int http_accept_socket(int server_fd)
{
	struct sockaddr_in client_addr;
	socklen_t client_len = sizeof(client_addr);

	int client_fd;
	do
	{
		client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
	} while (client_fd < 0 && errno == EINTR);

	if (client_fd < 0)
	{
		log_error("Error accepting request", errno);
		return -1;
	}

	return client_fd;
}

int http_show_response(int client_fd)
{
	const char *res = "HTTP/1.1 200 OK\r\nContent-Type: text/html; charset=utf-8\r\nConnection: close\r\n\r\n<html><body><h1>Got it, you can close this tab now!</h1></body></html>";
	int send_res = send(client_fd, res, strlen(res), 0);
	if (send_res < 0)
	{
		log_error("Error showing response", errno);
		return -1;
	}
	return 0;
}

int http_close_socket(int client_fd, int server_fd)
{
	int ret = 0;

	if (close(client_fd) < 0)
	{
		log_error("Error closing client_fd", errno);
		ret = -1;
	}

	if (close(server_fd) < 0)
	{
		log_error("Error closing server_fd", errno);
		ret = -1;
	}

	return ret;
}

int http_encode_url(const char str[], char **encoded_url)
{
	CURL *curl = curl_easy_init();
	if (!curl)
	{
		log_error("Error initializing CURL", errno);
		return -1;
	}

	char *output = curl_easy_escape(curl, str, 0);
	if (!output)
	{
		log_error("Error encoding URL", errno);
		curl_easy_cleanup(curl);
		return -1;
	}

	*encoded_url = output;

	curl_easy_cleanup(curl);

	return 0;
}

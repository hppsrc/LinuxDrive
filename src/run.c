#include "run.h"

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#include "http.h"
#include "log.h"

int run_handle_auth(void)
{
	log_info("Handling authentication...");

	int client_socket = http_create_server_socket();
	if (client_socket < 0)
	{
		log_error("Failed to create client socket", errno);
		return -1;
	}

	log_info("Opening browser for authentication...");
	system("xdg-open http://www.google.com");

	return 0;
}
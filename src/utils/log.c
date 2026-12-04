#include "log.h"

#include <stdio.h>
#include <errno.h>
#include <string.h>

void log_info(const char *message)
{
	printf("[INFO] %s\n", message);
}

void log_error(const char *message, int error_code)
{
	fprintf(stderr, "[ERROR] -> %s [%s]\n", message, strerror(error_code));
}
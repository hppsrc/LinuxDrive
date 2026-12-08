#include "file.h"

#include <stdio.h>
#include "define.h"
#include "log.h"

// int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

int file_exist_file(const char *file_path)
{
	FILE *fp = fopen(file_path, "r");
	int is_exist = 1;
	if (fp != NULL)
	{
		is_exist = 0;
		fclose(fp);
	}
	return is_exist;
}
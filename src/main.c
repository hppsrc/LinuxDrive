#include <stdio.h>

#include "cli.h"
#include "log.h"

int main(int argc, char *argv[])
{
	log_init();
	return cli_handle_args(argc, argv);
}

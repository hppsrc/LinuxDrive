#include "cli.h"

#include "define.h"
#include "log.h"
#include "run.h"

#include <stdio.h>
#include <string.h>

static void cli_print_help(void)
{
	printf("Usage: %s <command> [options]\n\n"
		   "Options:\n"
		   "\tauth     Configure credentials and sign in with Google\n\n"
		   "Commands:\n"
		   "\t-h  --help     Show this help message\n"
		   "\t-s  --setup    Guided first-time setup (auth + daemon + gui)\n"
		   "\t-d  --daemon   Manage the background sync daemon\n"
		   "\t-g  --gui      Launch the Qt interface\n"
		   "\t-v  --version  Show version information\n\n",
		   BRANDING);
}

static void cli_print_version(void)
{
	printf("%s v%s by %s\n", BRANDING, VERSION, AUTHOR);
}

int cli_handle_args(int argc, char *argv[])
{
	if (argc < 2)
	{
		cli_print_help();
		return 0;
	}

	if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
	{
		cli_print_help();
		return 0;
	}

	if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0)
	{
		cli_print_version();
		return 0;
	}

	if (strcmp(argv[1], "auth") == 0)
	{
		// No --file argument
		return run_handle_auth_no_file();
	}

	cli_print_help();
	return 0;
}
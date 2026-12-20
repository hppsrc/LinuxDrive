#include "system.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
#include <signal.h>

#include "log.h"
#include "define.h"

// ? Based on
// https://no-color.org/#:~:text=Example%20Implementation
int system_color_enabled(void)
{
	char *no_color = getenv("NO_COLOR");
	// color is enabled
	int color = 1;

	if (no_color != NULL && no_color[0] != '\0')
		// color is disabled
		color = 0;

	return color;
}

// ! AI assisted by Claude Sonnet 5.5 High
int system_open_url(const char *url)
{
	pid_t pid = fork();
	if (pid < 0)
	{
		log_error("Error creating process for xdg-open", errno);
		return -1;
	}

	if (pid == 0)
	{
		execlp("xdg-open", "xdg-open", url, (char *)NULL);
		_exit(127);
	}

	int status;
	if (waitpid(pid, &status, 0) < 0)
	{
		log_error("Error waiting for xdg-open", errno);
		return -1;
	}

	if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
	{
		log_warning("Could not open the browser, open the URL manually");
		return -1;
	}

	return 0;
}

// ? ORIGINAL VERSION DON'T USE
void LEGACY_system_open_url(char *url)
{
	log_warning_accent("This function", "LEGACY_system_open_url", "is disabled, keep for log porpuses, DO NOT USE.");
	system_destroy_execution();

	char cmd[2048];
	char warn[2048];
	snprintf(cmd, sizeof(cmd), "xdg-open %s", url);
	system(cmd);
	// ? don't do thism this ignore no color
	snprintf(warn, sizeof(warn), "System command \"%s%s%s\" was used", YELLOW_F, cmd, RESET);
	log_warning(warn);
}

void system_destroy_execution(void)
{
	abort();
}

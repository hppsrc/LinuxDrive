#include "run.h"

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <cjson/cJSON.h>

#include "http.h"
#include "log.h"
#include "file.h"
#include "define.h"

int run_handle_auth(void)
{

	log_info("Looking for existing credentials...");

	// find functtional env path
	char *xdg_home = getenv("XDG_CONFIG_HOME");
	if (xdg_home == NULL)
		log_error("XDG_CONFIG_HOME environment variable not set", errno);
	else
		log_info("XDG_CONFIG_HOME: %s", xdg_home);

	char *config_home = getenv("HOME");
	if (config_home == NULL)
		log_error("HOME environment variable not set", errno);
	else
		log_info("HOME: %s", config_home);

	char config_dir[256];
	if (xdg_home != NULL)
		snprintf(config_dir, sizeof(config_dir), "%s%s", xdg_home, LINUXDRIVE_PATH);
	else if (config_home != NULL)
		snprintf(config_dir, sizeof(config_dir), "%s/.config/%s", config_home, LINUXDRIVE_PATH);
	else
	{
		log_error("Neither XDG_CONFIG_HOME nor HOME environment variables are set", errno);
		return -1;
	}

	// concat the path to the configuration directory
	log_info("Configuration directory: %s", config_dir);

	char credentials_path[256];
	// TODO fix hard coded user0 path
	// ? do some dinamic user path detection based on the config dir
	snprintf(credentials_path, sizeof(credentials_path), "%s/user0/credentials.json", config_dir);
	if (file_exist_file(credentials_path) != 0)
	{
		log_error("Credentials file not found. Please run 'auth --file <path>' to configure credentials.", errno);
		log_info("Expected credentials file path: %s", credentials_path);
		return -1;
	}

	log_info("Credentials file found: %s", credentials_path);

	char *file_content = NULL;
	size_t file_size = 0;
	int result = file_read_file(credentials_path, &file_content, &file_size);
	if (result != 0)
	{
		log_error("Error reading credentials file", errno);
		return -1;
	}

	cJSON *json = cJSON_ParseWithLength(file_content, file_size);
	// free asap or get grounded by asan :(
	free(file_content);

	char *CLIENT_ID = json->child->child->valuestring;
	char *CLIENT_SECRET = json->child->child->next->next->next->next->next->valuestring;

	// ? Are we crazy?
	// log_info("client_id: %s", CLIENT_ID);
	// log_info("client_secret: %s", CLIENT_SECRET);

	cJSON_Delete(json);

	return 0;
}
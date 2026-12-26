#include "run.h"

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>

#include <cjson/cJSON.h>

#include "http.h"
#include "log.h"
#include "file.h"
#include "define.h"
#include "system.h"

int run_handle_auth_no_file(void)
{

	log_info("Looking for existing credentials...");

	// find functional env path
	// ! AI assisted and improved by Gemini 4 Hydrogen High
	char *xdg_home = getenv("XDG_CONFIG_HOME");
	if (xdg_home == NULL || xdg_home[0] == '\0')
		log_warning_accent("Environment variable", "XDG_CONFIG_HOME", "is not set");
	else
		log_info("XDG_CONFIG_HOME: %s", xdg_home);

	char *config_home = getenv("HOME");
	if (config_home == NULL || config_home[0] == '\0')
		log_warning_accent("Environment variable", "HOME", "is not set");
	else
		log_info("HOME: %s", config_home);

	char config_dir[PATH_MAX];
	if (xdg_home != NULL && xdg_home[0] != '\0')
		snprintf(config_dir, sizeof(config_dir), "%s/%s", xdg_home, LINUXDRIVE_PATH);
	else if (config_home != NULL && config_home[0] != '\0')
		snprintf(config_dir, sizeof(config_dir), "%s/.config/%s", config_home, LINUXDRIVE_PATH);
	else
	{
		log_error("Neither XDG_CONFIG_HOME nor HOME environment variables are set", errno);
		return -1;
	}

	// concat the path to the configuration directory
	log_info("Configuration directory: %s", config_dir);

	char credentials_path[PATH_MAX];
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

	log_info("Waiting for user to allow access...");

	// read json file
	char *file_content = NULL;
	size_t file_size = 0;
	if (file_read_file(credentials_path, &file_content, &file_size) != 0)
	{
		log_error("Error reading credentials file", errno);
		return -1;
	}

	cJSON *json = cJSON_ParseWithLength(file_content, file_size);
	// ! free asap or get grounded by asan :(
	free(file_content);

	// ! AI assisted by Claude Sonnet 5.5 High
	char final_url[PATH_MAX];
	char *REDIRECT_URI = NULL;
	char *SCOPE = NULL;

	// ? do this instead cause user like to broke everything
	cJSON *INSTALLED_JSON = cJSON_GetObjectItemCaseSensitive(json, "installed");
	cJSON *CLIENT_ID_JSON = cJSON_GetObjectItemCaseSensitive(INSTALLED_JSON, "client_id");
	cJSON *CLIENT_SECRET_JSON = cJSON_GetObjectItemCaseSensitive(INSTALLED_JSON, "client_secret");

	if (!cJSON_IsString(CLIENT_ID_JSON) || !cJSON_IsString(CLIENT_SECRET_JSON))
	{
		log_error("Error with credentials.json", 0);
		cJSON_Delete(json);
		return -1;
	}

	char *CLIENT_ID = CLIENT_ID_JSON->valuestring;
	char *CLIENT_SECRET = CLIENT_SECRET_JSON->valuestring;

	if (http_encode_string(LOCALHOST, &REDIRECT_URI) != 0 ||
		http_encode_string("https://www.googleapis.com/auth/drive.readonly", &SCOPE) != 0)
	{
		log_error("Error encoding URL", errno);
		free(REDIRECT_URI);
		cJSON_Delete(json);
		return -1;
	}

	snprintf(final_url, sizeof(final_url), "%s?client_id=%s&redirect_uri=%s&response_type=code&scope=%s&access_type=offline",
			 ACCOUNT_AUTH_URL, CLIENT_ID, REDIRECT_URI, SCOPE);

	log_debug("Starting \"%s\" on browser", final_url);
	system_open_url(final_url);

	// ? Are we crazy?
	log_debug("client_id: %s", CLIENT_ID);
	log_debug("client_secret: %s", CLIENT_SECRET);

	// socket, create, accept, response
	int socket_result = http_create_server_socket();
	if (socket_result < 0)
	{
		log_error("Error creating socket", errno);
		cJSON_Delete(json);
		return -1;
	}

	int accept_result = http_accept_socket(socket_result);
	if (accept_result < 0)
	{
		log_error("Error accepting request", errno);
		cJSON_Delete(json);
		return -1;
	}

	int response_result = http_show_response(accept_result);
	if (response_result < 0)
	{
		log_error("Error seding request", errno);
		cJSON_Delete(json);
		return -1;
	}

	// int close_result = http_close_socket(accept_result, socket_result);
	// if (close_result < 0)
	// {
	// 	log_error("Error closing request", errno);
	// 	cJSON_Delete(json);
	// 	return -1;
	// }

	// save response
	char res[HTTP_BUF_SIZE];
	ssize_t size = recv(accept_result, res, sizeof(res) - 1, 0);
	if (size <= 0)
	{
		log_error("Error reading response", errno);
		return -1;
	}
	res[size] = '\0';

	// print response
	log_debug("%s", res);

	// ! AI assisted by Claude Sonnet 5.5 High
	const char *start = strstr(res, "code=");
	if (start == NULL)
	{
		log_warning("No authorization code in the response (login cancelled?)");
		cJSON_Delete(json);
		return -1;
	}
	start += strlen("code=");

	// the value ends at '&', a space (end of the request line) or a line break
	size_t len = strcspn(start, "& \r\n");

	char CODE[512];
	if (len == 0 || len >= sizeof(CODE))
	{
		log_warning("Invalid authorization code");
		cJSON_Delete(json);
		return -1;
	}
	memcpy(CODE, start, len);
	CODE[len] = '\0';
	log_debug("Login code is: %s", CODE);
	log_success("Got server response.");

	// send request for auth code
	// ! AI assisted by Claude Sonnet 5.5
	char *google_response = NULL;
	char *CODE_ENC = NULL;
	char *ID_ENC = NULL;
	char *SECRET_ENC = NULL;

	if (http_encode_string(CODE, &CODE_ENC) != 0 ||
		http_encode_string(CLIENT_ID, &ID_ENC) != 0 ||
		http_encode_string(CLIENT_SECRET, &SECRET_ENC) != 0)
	{
		log_error("Error encoding POST fields", errno);
		free(CODE_ENC);
		free(ID_ENC);
		free(SECRET_ENC);
		free(REDIRECT_URI);
		cJSON_Delete(json);
		return -1;
	}

	char body[PATH_MAX];
	snprintf(body, sizeof(body),
			 "code=%s&client_id=%s&client_secret=%s&redirect_uri=%s&grant_type=authorization_code",
			 CODE_ENC, ID_ENC, SECRET_ENC, REDIRECT_URI);

	long http_status = 0;
	int post_result = http_curl_post(OAUTH2_AUTH_URL, body, &google_response, &http_status);
	log_debug("POST sent, result: %d", post_result);
	log_debug("Response: %s", google_response);
	log_success("Access token granted.");

	// TODO: this is a temporal way to save
	// * use something like libsecret for secure saving
	if (file_write_file(config_dir, "token.json", google_response) != 0)
	{
		log_error("Error saving token access", errno);
		free(CODE_ENC);
		free(ID_ENC);
		free(SECRET_ENC);
		free(REDIRECT_URI);
		cJSON_Delete(json);
		return -1;
	}

	free(CODE_ENC);
	free(ID_ENC);
	free(SECRET_ENC);
	free(REDIRECT_URI);
	free(SCOPE);
	free(google_response);
	cJSON_Delete(json);
	return 0;
}
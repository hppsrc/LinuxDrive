#include <curl/curl.h>
#include <stdio.h>

#include "define.h"
#include "cli.h"
#include "log.h"

int main(int argc, char *argv[])
{

	return cli_handle_args(argc, argv);

	// CURL *curl;
	// CURLcode result = curl_global_init(CURL_GLOBAL_ALL);

	// if (result != CURLE_OK)
	// 	return (int)result;

	// curl = curl_easy_init();
	// if (curl)
	// {
	// 	curl_easy_setopt(curl, CURLOPT_URL, "https://example.org");
	// 	curl_easy_setopt(curl, CURLOPT_CA_CACHE_TIMEOUT, 604800L);

	// 	result = curl_easy_perform(curl);

	// 	if (result != CURLE_OK)
	// 		fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));

	// 	char *ct;
	// 	int http_response;

	// 	result = curl_easy_getinfo(curl, CURLINFO_HTTP_CODE, &http_response);
	// 	result = curl_easy_getinfo(curl, CURLINFO_CONTENT_TYPE, &ct);

	// 	if ((result == CURLE_OK) && ct && http_response)
	// 		printf("\nCT: %s\nCODE:%i\n", ct, http_response);

	// 	curl_easy_cleanup(curl);
	// }

	// curl_global_cleanup();

	// return (int)result;
}

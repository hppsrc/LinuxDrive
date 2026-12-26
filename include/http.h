#ifndef HTTP_H
#define HTTP_H

int http_create_server_socket(void);
int http_accept_socket(int server_fd);
int http_show_response(int client_fd);
int http_close_socket(int client_fd, int server_fd);
int http_encode_string(const char str[], char **encoded_url);
int http_curl_post(const char *url, const char *fields, char **response, long *http_status);

#endif
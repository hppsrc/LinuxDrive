#ifndef HTTP_H
#define HTTP_H

int http_create_server_socket(void);
int http_accept_socket(int server_fd);
int http_show_response(int client_fd);
int http_close_socket(int client_fd, int server_fd);
int http_encode_url(const char str[], char **encoded_url);

#endif
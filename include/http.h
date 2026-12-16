#ifndef HTTP_H
#define HTTP_H

int http_create_server_socket(void);
int http_encode_url(const char str[], char **encoded_url);

#endif
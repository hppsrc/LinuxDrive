#ifndef FILE_H
#define FILE_H

#include <stddef.h>

int file_exist_file(const char *file_path);
int file_read_file(const char *file_path, char **buffer, size_t *size);

#endif
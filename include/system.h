#ifndef SYSTEM_H
#define SYSTEM_H

int system_color_enabled(void);
int system_open_url(const char *url);
void LEGACY_system_open_url(char *url);
void system_destroy_execution(void);

#endif
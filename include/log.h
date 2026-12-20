#ifndef LOG_H
#define LOG_H

void log_init(void);

void log_info(const char *fmt, ...);
void log_success(const char *message);
void log_warning(const char *message);
void log_warning_accent(const char *pt1_msg, const char *important, const char *pt2_msg);
void log_error(const char *message, int error_code);

#ifdef DEBUG
void log_debug(const char *fmt, ...);
#else
#define log_debug(...) ((void)0)
#endif

#endif
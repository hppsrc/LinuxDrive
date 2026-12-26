#ifndef DEFINE_H
#define DEFINE_H

#define BRANDING "LinuxDrive"
#define AUTHOR "Hppsrc"
#define VERSION "0.1.0"
#define LICENSE "GPLv3"
#define LOCALHOST "http://127.0.0.1:9867"
#define PORT 9867
#define LINUXDRIVE_PATH "hppsrc/linuxdrive"
#define PATH_MAX 4096
#define HTTP_BUF_SIZE 4096

// if undefined, use "auth --file <path>" for auto configuration
// or use "auth" for manual configuration
// or set $XDG_CONFIG_HOME/hppsrc/linuxdrive/user0/credentials.env as key=value pairs
// required keys: APP_ID, APP_SECRET
#define ACCOUNT_AUTH_URL "https://accounts.google.com/o/oauth2/v2/auth"
#define OAUTH2_AUTH_URL "https://oauth2.googleapis.com/token"
#define APP_SECRET ""
#define APP_ID ""

// ! AI assisted by Claude Sonnet 5.5 Low
// ? Based on https://stackoverflow.com/a/2616912
#define BLACK_F "\033[1;30m"
#define RED_F "\033[1;31m"
#define GREEN_F "\033[1;32m"
#define YELLOW_F "\033[1;33m"
#define BLUE_F "\033[1;34m"
#define MAGENTA_F "\033[1;35m"
#define CYAN_F "\033[1;36m"
#define WHITE_F "\033[1;37m"

#define BLACK_B "\033[40m"
#define RED_B "\033[41m"
#define GREEN_B "\033[42m"
#define YELLOW_B "\033[43m"
#define BLUE_B "\033[44m"
#define MAGENTA_B "\033[45m"
#define CYAN_B "\033[46m"
#define WHITE_B "\033[47m"

#define RESET "\033[0m"

#endif
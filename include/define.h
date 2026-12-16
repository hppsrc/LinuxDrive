#ifndef DEFINE_H
#define DEFINE_H

#define BRANDING "LinuxDrive"
#define AUTHOR "Hppsrc"
#define VERSION "0.1.0"
#define LICENSE "GPLv3"
#define LOCALHOST "http://127.0.0.1:9867"
#define PORT 9867
#define LINUXDRIVE_PATH "hppsrc/linuxdrive"

// if undefined, use "auth --file <path>" for auto configuration
// or use "auth" for manual configuration
// or set $XDG_CONFIG_HOME/hppsrc/linuxdrive/user0/credentials.env as key=value pairs
// required keys: APP_ID, APP_SECRET
#define OAUTH_AUTH_URL "https://accounts.google.com/o/oauth2/v2/auth"
#define APP_SECRET ""
#define APP_ID ""

#endif
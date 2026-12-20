#ifndef FILE_SCHEMA_H
#define FILE_SCHEMA_H

#define MAIN_SETTINGS_FILE_SCHEMA(entry)                                                    \
    entry(SETTINGS_NETWORK_HOSTNAME, "hostname", TEXT, "localhost"),                        \
    entry(SETTINGS_NETWORK_PORT, "port", NUMBER, 25565),                                    \
    entry(SETTINGS_NETWORK_POOLSIZE, "poolsize", NUMBER, 30),                               \
    entry(SETTINGS_SERVER_NAME, "name", TEXT, "Default Name"),                              \
    entry(SETTINGS_SERVER_ONLINE_MODE, "online-mode", TEXT, "false"),                       \
    entry(SETTINGS_SERVER_FAVICON, "favicon", TEXT, ""),                                    \
    entry(SETTINGS_SERVER_MAXONLINE, "max-players", NUMBER, 30),                            \
    entry(SETTINGS_SERVER_MOTD, "motd", TEXT, "§6This server is ready for HIGH loads")


#endif

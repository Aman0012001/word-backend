#ifndef CONFIG_H
#define CONFIG_H

#include <stdlib.h>
#include <string.h>

// Server configuration
#define DEFAULT_SERVER_PORT "8080"
#define DEFAULT_SERVER_HOST "0.0.0.0"
#define MAX_REQUEST_SIZE 16384

// Database configuration
#define DEFAULT_DB_HOST "localhost"
#define DEFAULT_DB_PORT 3306
#define DEFAULT_DB_NAME "word_tracker"
#define DEFAULT_DB_USER "root"
#define DEFAULT_DB_PASSWORD ""
#define DEFAULT_DB_POOL_SIZE 10
#define MAX_QUERY_SIZE 4096

// JWT configuration
#define DEFAULT_JWT_SECRET "change-this-secret-in-production"
#define DEFAULT_JWT_EXPIRY 86400  // 24 hours in seconds

// CORS configuration
#define DEFAULT_CORS_ORIGIN "http://localhost:4200"

// Buffer sizes
#define MAX_USERNAME_LEN 100
#define MAX_EMAIL_LEN 255
#define MAX_PASSWORD_LEN 255
#define MAX_HASH_LEN 255
#define MAX_TOKEN_LEN 512
#define MAX_JSON_SIZE 8192

// Configuration structure
typedef struct {
    char *server_port;
    char *server_host;
    char *db_host;
    int db_port;
    char *db_name;
    char *db_user;
    char *db_password;
    int db_pool_size;
    char *jwt_secret;
    int jwt_expiry;
    char *cors_origin;
} Config;

// Global configuration instance
extern Config g_config;

// Configuration functions
void config_init(void);
void config_cleanup(void);
char* config_get_env(const char *key, const char *default_value);

#endif // CONFIG_H

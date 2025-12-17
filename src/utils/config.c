#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global configuration instance
Config g_config = {0};

// Get environment variable or return default
char *config_get_env(const char *key, const char *default_value) {
  char *value = getenv(key);
  if (value && strlen(value) > 0) {
    return strdup(value);
  }
  return strdup(default_value);
}

// Initialize configuration from environment variables
void config_init(void) {
  // Server configuration
  g_config.server_port = config_get_env("SERVER_PORT", DEFAULT_SERVER_PORT);
  g_config.server_host = config_get_env("SERVER_HOST", DEFAULT_SERVER_HOST);

  // Database configuration
  g_config.db_host = config_get_env("DB_HOST", DEFAULT_DB_HOST);

  char *db_port_str = config_get_env("DB_PORT", "3306");
  g_config.db_port = atoi(db_port_str);
  free(db_port_str);

  g_config.db_name = config_get_env("DB_NAME", DEFAULT_DB_NAME);
  g_config.db_user = config_get_env("DB_USER", DEFAULT_DB_USER);
  g_config.db_password = config_get_env("DB_PASSWORD", DEFAULT_DB_PASSWORD);

  char *pool_size_str = config_get_env("DB_POOL_SIZE", "10");
  g_config.db_pool_size = atoi(pool_size_str);
  free(pool_size_str);

  // JWT configuration
  g_config.jwt_secret = config_get_env("JWT_SECRET", DEFAULT_JWT_SECRET);

  char *jwt_expiry_str = config_get_env("JWT_EXPIRY", "86400");
  g_config.jwt_expiry = atoi(jwt_expiry_str);
  free(jwt_expiry_str);

  // CORS configuration
  g_config.cors_origin = config_get_env("CORS_ORIGIN", DEFAULT_CORS_ORIGIN);
}

// Cleanup configuration
void config_cleanup(void) {
  free(g_config.server_port);
  free(g_config.server_host);
  free(g_config.db_host);
  free(g_config.db_name);
  free(g_config.db_user);
  free(g_config.db_password);
  free(g_config.jwt_secret);
  free(g_config.cors_origin);

  memset(&g_config, 0, sizeof(Config));
}

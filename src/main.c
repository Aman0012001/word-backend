#include "config.h"
#include "database.h"
#include "server.h"
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


// Global configuration
Config g_config;

// Server instance
static Server g_server;

// Signal handler for graceful shutdown
static void signal_handler(int signum) {
  (void)signum;
  printf("\n🛑 Shutting down server...\n");
  server_stop(&g_server);
}

int main(void) {
  printf("🚀 Word Tracker Backend Server (Pure C)\n");
  printf("========================================\n\n");

  // Initialize configuration
  config_init();

  printf("📋 Configuration:\n");
  printf("   Server: %s:%s\n", g_config.server_host, g_config.server_port);
  printf("   Database: %s@%s:%d/%s\n", g_config.db_user, g_config.db_host,
         g_config.db_port, g_config.db_name);
  printf("   CORS Origin: %s\n", g_config.cors_origin);
  printf("   Pool Size: %d connections\n\n", g_config.db_pool_size);

  // Initialize database connection pool
  printf("🔌 Initializing database connection pool...\n");
  if (!db_init(g_config.db_host, g_config.db_port, g_config.db_user,
               g_config.db_password, g_config.db_name, g_config.db_pool_size)) {
    fprintf(stderr, "❌ Failed to initialize database\n");
    config_cleanup();
    return 1;
  }
  printf("✅ Database pool initialized (%d connections)\n\n",
         g_config.db_pool_size);

  // Initialize HTTP server
  printf("🌐 Initializing HTTP server...\n");
  if (!server_init(&g_server, g_config.server_host, g_config.server_port)) {
    fprintf(stderr, "❌ Failed to initialize server\n");
    db_cleanup();
    config_cleanup();
    return 1;
  }
  printf("✅ Server initialized\n\n");

  // Setup signal handlers for graceful shutdown
  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  // Start server
  printf("🎯 Server listening on http://%s:%s\n", g_config.server_host,
         g_config.server_port);
  printf("📡 Ready to accept connections...\n");
  printf("   Press Ctrl+C to stop\n\n");

  server_start(&g_server);

  // Cleanup
  printf("\n🧹 Cleaning up resources...\n");
  server_cleanup(&g_server);
  db_cleanup();
  config_cleanup();

  printf("✅ Shutdown complete\n");
  return 0;
}

#ifndef SERVER_H
#define SERVER_H

#include <mongoose.h>
#include <stdbool.h>

// Server structure
typedef struct {
  struct mg_mgr mgr;
  const char *port;
  const char *host;
  bool running;
} Server;

// Initialize server
bool server_init(Server *server, const char *host, const char *port);

// Start server
void server_start(Server *server);

// Stop server
void server_stop(Server *server);

// Cleanup server
void server_cleanup(Server *server);

#endif // SERVER_H

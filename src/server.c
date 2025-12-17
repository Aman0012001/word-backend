#include "server.h"
#include "config.h"
#include "router.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


extern Config g_config;

// Event handler
static void ev_handler(struct mg_connection *c, int ev, void *ev_data) {
  if (ev == MG_EV_HTTP_MSG) {
    handle_request(c, ev, ev_data);
  }
}

// Initialize server
bool server_init(Server *server, const char *host, const char *port) {
  if (!server || !host || !port) {
    return false;
  }

  server->host = host;
  server->port = port;
  server->running = false;

  // Initialize Mongoose event manager
  mg_mgr_init(&server->mgr);

  // Create listening address
  char addr[256];
  snprintf(addr, sizeof(addr), "http://%s:%s", host, port);

  // Start HTTP listener
  struct mg_connection *c =
      mg_http_listen(&server->mgr, addr, ev_handler, NULL);
  if (!c) {
    fprintf(stderr, "Failed to create listener on %s\n", addr);
    mg_mgr_free(&server->mgr);
    return false;
  }

  server->running = true;
  return true;
}

// Start server (blocking)
void server_start(Server *server) {
  if (!server || !server->running) {
    return;
  }

  // Event loop
  while (server->running) {
    mg_mgr_poll(&server->mgr, 1000); // Poll every 1000ms
  }
}

// Stop server
void server_stop(Server *server) {
  if (server) {
    server->running = false;
  }
}

// Cleanup server
void server_cleanup(Server *server) {
  if (!server) {
    return;
  }

  mg_mgr_free(&server->mgr);
  server->running = false;
}

#ifndef ROUTER_H
#define ROUTER_H

#include <mongoose.h>

// Route handler function
void handle_request(struct mg_connection *c, int ev, void *ev_data);

// Extract JWT token from Authorization header
char *extract_token(struct mg_http_message *hm);

// Extract user ID from JWT token
int get_user_id_from_token(const char *token);

// Parse route parameters
int parse_route_param(const char *uri, const char *pattern, int param_index);

#endif // ROUTER_H

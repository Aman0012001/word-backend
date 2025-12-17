#include "router.h"
#include "controllers.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Extract JWT token from Authorization header
char *extract_token(struct mg_http_message *hm) {
  struct mg_str *auth_header = mg_http_get_header(hm, "Authorization");
  if (!auth_header) {
    return NULL;
  }

  // Check for "Bearer " prefix
  if (auth_header->len < 7 || strncmp(auth_header->ptr, "Bearer ", 7) != 0) {
    return NULL;
  }

  // Extract token (skip "Bearer ")
  size_t token_len = auth_header->len - 7;
  char *token = malloc(token_len + 1);
  if (!token) {
    return NULL;
  }

  memcpy(token, auth_header->ptr + 7, token_len);
  token[token_len] = '\0';

  return token;
}

// Get user ID from JWT token
int get_user_id_from_token(const char *token) {
  if (!token) {
    return -1;
  }

  if (!jwt_verify(token)) {
    return -1;
  }

  return jwt_get_user_id(token);
}

// Parse route parameter (e.g., /challenges/123 -> 123)
int parse_route_param(const char *uri, const char *pattern, int param_index) {
  if (!uri || !pattern) {
    return -1;
  }

  // Simple parameter extraction
  // This is a basic implementation - a production router would be more robust
  const char *ptr = uri;
  int current_index = 0;

  while (*ptr) {
    if (*ptr == '/') {
      current_index++;
      if (current_index == param_index) {
        ptr++;
        return atoi(ptr);
      }
    }
    ptr++;
  }

  return -1;
}

// Main request handler
void handle_request(struct mg_connection *c, int ev, void *ev_data) {
  struct mg_http_message *hm = (struct mg_http_message *)ev_data;

  // Handle OPTIONS (CORS preflight)
  if (mg_vcmp(&hm->method, "OPTIONS") == 0) {
    HttpResponse *response = response_create(200, "text/plain", "OK");
    response_send(c, response);
    return;
  }

  // Extract URI
  char uri[256] = {0};
  snprintf(uri, sizeof(uri), "%.*s", (int)hm->uri.len, hm->uri.ptr);

  printf("📨 %.*s %s\n", (int)hm->method.len, hm->method.ptr, uri);

  // ========================================================================
  // Public Routes (no authentication required)
  // ========================================================================

  // POST /auth/login
  if (mg_http_match_uri(hm, "/auth/login") &&
      mg_vcmp(&hm->method, "POST") == 0) {
    auth_login(c, hm);
    return;
  }

  // POST /auth/register
  if (mg_http_match_uri(hm, "/auth/register") &&
      mg_vcmp(&hm->method, "POST") == 0) {
    auth_register(c, hm);
    return;
  }

  // GET /challenges (list all challenges)
  if (mg_http_match_uri(hm, "/challenges") &&
      mg_vcmp(&hm->method, "GET") == 0) {
    challenge_list(c, hm);
    return;
  }

  // GET /challenges/:id
  if (strncmp(uri, "/challenges/", 12) == 0 &&
      mg_vcmp(&hm->method, "GET") == 0) {
    int challenge_id = parse_route_param(uri, "/challenges/:id", 2);
    if (challenge_id > 0) {
      challenge_get(c, hm, challenge_id);
      return;
    }
  }

  // GET /community
  if (mg_http_match_uri(hm, "/community") && mg_vcmp(&hm->method, "GET") == 0) {
    community_list(c, hm);
    return;
  }

  // ========================================================================
  // Protected Routes (authentication required)
  // ========================================================================

  // Extract and verify JWT token
  char *token = extract_token(hm);
  if (!token) {
    HttpResponse *response = response_error(
        401, "Unauthorized", "Missing or invalid authorization token");
    response_send(c, response);
    return;
  }

  int user_id = get_user_id_from_token(token);
  free(token);

  if (user_id < 0) {
    HttpResponse *response =
        response_error(401, "Unauthorized", "Invalid or expired token");
    response_send(c, response);
    return;
  }

  // GET /user/profile
  if (mg_http_match_uri(hm, "/user/profile") &&
      mg_vcmp(&hm->method, "GET") == 0) {
    user_get_profile(c, hm, user_id);
    return;
  }

  // GET /dashboard/stats
  if (mg_http_match_uri(hm, "/dashboard/stats") &&
      mg_vcmp(&hm->method, "GET") == 0) {
    dashboard_get_stats(c, hm, user_id);
    return;
  }

  // POST /challenges/join
  if (mg_http_match_uri(hm, "/challenges/join") &&
      mg_vcmp(&hm->method, "POST") == 0) {
    challenge_join(c, hm, user_id);
    return;
  }

  // GET /notifications
  if (mg_http_match_uri(hm, "/notifications") &&
      mg_vcmp(&hm->method, "GET") == 0) {
    notification_list(c, hm, user_id);
    return;
  }

  // ========================================================================
  // 404 Not Found
  // ========================================================================

  HttpResponse *response =
      response_error(404, "Not Found", "The requested endpoint does not exist");
  response_send(c, response);
}

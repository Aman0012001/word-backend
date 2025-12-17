#ifndef UTILS_H
#define UTILS_H

#include "database.h"
#include <cjson/cJSON.h>
#include <stdbool.h>


// ============================================================================
// JSON Utilities
// ============================================================================

// Create JSON response
cJSON *json_create_response(bool success, const char *message);
cJSON *json_create_error(const char *error, const char *message);
cJSON *json_create_success(cJSON *data, const char *message);

// Parse JSON from string
cJSON *json_parse(const char *json_str);

// Get JSON field values
const char *json_get_string(cJSON *json, const char *key);
int json_get_int(cJSON *json, const char *key);
bool json_get_bool(cJSON *json, const char *key);

// ============================================================================
// JWT Utilities
// ============================================================================

// Generate JWT token
char *jwt_generate(int user_id, const char *email, const char *username);

// Verify JWT token
bool jwt_verify(const char *token);

// Extract user ID from token
int jwt_get_user_id(const char *token);

// Extract email from token
char *jwt_get_email(const char *token);

// ============================================================================
// Hash Utilities
// ============================================================================

// Hash password using Argon2
char *hash_password(const char *password);

// Verify password against hash
bool hash_verify(const char *password, const char *hash);

// ============================================================================
// String Utilities
// ============================================================================

// Safe string copy
char *str_copy(const char *src);

// String concatenation
char *str_concat(const char *str1, const char *str2);

// Trim whitespace
char *str_trim(const char *str);

// Check if string is empty
bool str_is_empty(const char *str);

// URL decode
char *url_decode(const char *str);

// ============================================================================
// Response Utilities
// ============================================================================

// HTTP response structure
typedef struct {
  int status_code;
  char *content_type;
  char *body;
  size_t body_len;
} HttpResponse;

// Create HTTP response
HttpResponse *response_create(int status_code, const char *content_type,
                              const char *body);

// Create JSON response
HttpResponse *response_json(int status_code, cJSON *json);

// Create success response
HttpResponse *response_success(cJSON *data, const char *message);

// Create error response
HttpResponse *response_error(int status_code, const char *error,
                             const char *message);

// Free response
void response_free(HttpResponse *response);

// Send response via Mongoose
void response_send(struct mg_connection *c, HttpResponse *response);

#endif // UTILS_H

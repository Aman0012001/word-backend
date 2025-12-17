#include "config.h"
#include "utils.h"
#include <jwt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


extern Config g_config;

// Generate JWT token
char *jwt_generate(int user_id, const char *email, const char *username) {
  if (!email || !username) {
    return NULL;
  }

  jwt_t *jwt = NULL;
  char *token = NULL;

  // Create JWT object
  if (jwt_new(&jwt) != 0) {
    fprintf(stderr, "Failed to create JWT\n");
    return NULL;
  }

  // Set algorithm
  if (jwt_set_alg(jwt, JWT_ALG_HS256, (unsigned char *)g_config.jwt_secret,
                  strlen(g_config.jwt_secret)) != 0) {
    fprintf(stderr, "Failed to set JWT algorithm\n");
    jwt_free(jwt);
    return NULL;
  }

  // Set claims
  time_t now = time(NULL);
  time_t exp = now + g_config.jwt_expiry;

  jwt_add_grant_int(jwt, "user_id", user_id);
  jwt_add_grant(jwt, "email", email);
  jwt_add_grant(jwt, "username", username);
  jwt_add_grant_int(jwt, "iat", now);
  jwt_add_grant_int(jwt, "exp", exp);

  // Encode token
  token = jwt_encode_str(jwt);
  if (!token) {
    fprintf(stderr, "Failed to encode JWT\n");
    jwt_free(jwt);
    return NULL;
  }

  // Duplicate token before freeing JWT
  char *result = strdup(token);
  jwt_free(jwt);

  return result;
}

// Verify JWT token
bool jwt_verify(const char *token) {
  if (!token) {
    return false;
  }

  jwt_t *jwt = NULL;

  // Decode and verify
  if (jwt_decode(&jwt, token, (unsigned char *)g_config.jwt_secret,
                 strlen(g_config.jwt_secret)) != 0) {
    return false;
  }

  // Check expiration
  time_t now = time(NULL);
  long exp = jwt_get_grant_int(jwt, "exp");

  jwt_free(jwt);

  return (exp > now);
}

// Extract user ID from token
int jwt_get_user_id(const char *token) {
  if (!token) {
    return -1;
  }

  jwt_t *jwt = NULL;

  if (jwt_decode(&jwt, token, (unsigned char *)g_config.jwt_secret,
                 strlen(g_config.jwt_secret)) != 0) {
    return -1;
  }

  long user_id = jwt_get_grant_int(jwt, "user_id");
  jwt_free(jwt);

  return (int)user_id;
}

// Extract email from token
char *jwt_get_email(const char *token) {
  if (!token) {
    return NULL;
  }

  jwt_t *jwt = NULL;

  if (jwt_decode(&jwt, token, (unsigned char *)g_config.jwt_secret,
                 strlen(g_config.jwt_secret)) != 0) {
    return NULL;
  }

  const char *email = jwt_get_grant(jwt, "email");
  char *result = email ? strdup(email) : NULL;

  jwt_free(jwt);
  return result;
}

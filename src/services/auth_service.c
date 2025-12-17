#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Login user
AuthResult *auth_service_login(const char *email, const char *password) {
  if (!email || !password) {
    return NULL;
  }

  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  // Prepare query
  const char *query = "SELECT id, username, email, password_hash FROM users "
                      "WHERE email = ? LIMIT 1";
  MYSQL_STMT *stmt = db_prepare(conn, query);
  if (!stmt) {
    db_release_connection(conn);
    return NULL;
  }

  // Bind parameters
  MYSQL_BIND params[1];
  memset(params, 0, sizeof(params));

  unsigned long email_len = strlen(email);
  params[0].buffer_type = MYSQL_TYPE_STRING;
  params[0].buffer = (char *)email;
  params[0].buffer_length = email_len;
  params[0].length = &email_len;

  if (mysql_stmt_bind_param(stmt, params) != 0) {
    db_stmt_close(stmt);
    db_release_connection(conn);
    return NULL;
  }

  // Execute
  if (!db_stmt_execute(stmt)) {
    db_stmt_close(stmt);
    db_release_connection(conn);
    return NULL;
  }

  // Bind results
  MYSQL_BIND results[4];
  memset(results, 0, sizeof(results));

  int user_id;
  char username[MAX_USERNAME_LEN];
  char email_result[MAX_EMAIL_LEN];
  char password_hash[MAX_HASH_LEN];
  unsigned long username_len, email_result_len, hash_len;

  results[0].buffer_type = MYSQL_TYPE_LONG;
  results[0].buffer = &user_id;

  results[1].buffer_type = MYSQL_TYPE_STRING;
  results[1].buffer = username;
  results[1].buffer_length = sizeof(username);
  results[1].length = &username_len;

  results[2].buffer_type = MYSQL_TYPE_STRING;
  results[2].buffer = email_result;
  results[2].buffer_length = sizeof(email_result);
  results[2].length = &email_result_len;

  results[3].buffer_type = MYSQL_TYPE_STRING;
  results[3].buffer = password_hash;
  results[3].buffer_length = sizeof(password_hash);
  results[3].length = &hash_len;

  if (mysql_stmt_bind_result(stmt, results) != 0) {
    db_stmt_close(stmt);
    db_release_connection(conn);
    return NULL;
  }

  // Fetch result
  int fetch_result = mysql_stmt_fetch(stmt);
  db_stmt_close(stmt);
  db_release_connection(conn);

  if (fetch_result != 0) {
    // User not found
    return NULL;
  }

  // Verify password
  if (!hash_verify(password, password_hash)) {
    return NULL;
  }

  // Create auth result
  AuthResult *result = malloc(sizeof(AuthResult));
  if (!result) {
    return NULL;
  }

  result->user_id = user_id;
  result->username = strdup(username);
  result->email = strdup(email_result);
  result->token = jwt_generate(user_id, email_result, username);

  return result;
}

// Register new user
bool auth_service_register(const char *username, const char *email,
                           const char *password) {
  if (!username || !email || !password) {
    return false;
  }

  // Hash password
  char *hash = hash_password(password);
  if (!hash) {
    return false;
  }

  DBConnection *conn = db_get_connection();
  if (!conn) {
    free(hash);
    return false;
  }

  // Prepare query
  const char *query =
      "INSERT INTO users (username, email, password_hash) VALUES (?, ?, ?)";
  MYSQL_STMT *stmt = db_prepare(conn, query);
  if (!stmt) {
    db_release_connection(conn);
    free(hash);
    return false;
  }

  // Bind parameters
  MYSQL_BIND params[3];
  memset(params, 0, sizeof(params));

  unsigned long username_len = strlen(username);
  unsigned long email_len = strlen(email);
  unsigned long hash_len = strlen(hash);

  params[0].buffer_type = MYSQL_TYPE_STRING;
  params[0].buffer = (char *)username;
  params[0].buffer_length = username_len;
  params[0].length = &username_len;

  params[1].buffer_type = MYSQL_TYPE_STRING;
  params[1].buffer = (char *)email;
  params[1].buffer_length = email_len;
  params[1].length = &email_len;

  params[2].buffer_type = MYSQL_TYPE_STRING;
  params[2].buffer = hash;
  params[2].buffer_length = hash_len;
  params[2].length = &hash_len;

  if (mysql_stmt_bind_param(stmt, params) != 0) {
    db_stmt_close(stmt);
    db_release_connection(conn);
    free(hash);
    return false;
  }

  // Execute
  bool success = db_stmt_execute(stmt);

  db_stmt_close(stmt);
  db_release_connection(conn);
  free(hash);

  return success;
}

// Free auth result
void auth_result_free(AuthResult *result) {
  if (!result) {
    return;
  }

  free(result->username);
  free(result->email);
  free(result->token);
  free(result);
}

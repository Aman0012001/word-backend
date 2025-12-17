#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Get user by ID
User *user_service_get_by_id(int user_id) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT id, username, email, bio, created_at FROM users WHERE id = "
           "%d LIMIT 1",
           user_id);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return NULL;
  }

  MYSQL_ROW row = mysql_fetch_row(result);
  if (!row) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  User *user = malloc(sizeof(User));
  if (!user) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  user->id = atoi(row[0]);
  user->username = row[1] ? strdup(row[1]) : NULL;
  user->email = row[2] ? strdup(row[2]) : NULL;
  user->bio = row[3] ? strdup(row[3]) : NULL;
  user->created_at = row[4] ? strdup(row[4]) : NULL;

  db_free_result(result);
  db_release_connection(conn);

  return user;
}

// Get user by email
User *user_service_get_by_email(const char *email) {
  if (!email) {
    return NULL;
  }

  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char *escaped_email = db_escape_string(conn, email);
  if (!escaped_email) {
    db_release_connection(conn);
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT id, username, email, bio, created_at FROM users WHERE email "
           "= '%s' LIMIT 1",
           escaped_email);
  free(escaped_email);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return NULL;
  }

  MYSQL_ROW row = mysql_fetch_row(result);
  if (!row) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  User *user = malloc(sizeof(User));
  if (!user) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  user->id = atoi(row[0]);
  user->username = row[1] ? strdup(row[1]) : NULL;
  user->email = row[2] ? strdup(row[2]) : NULL;
  user->bio = row[3] ? strdup(row[3]) : NULL;
  user->created_at = row[4] ? strdup(row[4]) : NULL;

  db_free_result(result);
  db_release_connection(conn);

  return user;
}

// Update user profile
bool user_service_update_profile(int user_id, const char *username,
                                 const char *bio) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return false;
  }

  char *escaped_username = username ? db_escape_string(conn, username) : NULL;
  char *escaped_bio = bio ? db_escape_string(conn, bio) : NULL;

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "UPDATE users SET username = '%s', bio = '%s' WHERE id = %d",
           escaped_username ? escaped_username : "",
           escaped_bio ? escaped_bio : "", user_id);

  free(escaped_username);
  free(escaped_bio);

  bool success = db_execute(conn, query);
  db_release_connection(conn);

  return success;
}

// Free user struct
void user_free(User *user) {
  if (!user) {
    return;
  }

  free(user->username);
  free(user->email);
  free(user->bio);
  free(user->created_at);
  free(user);
}

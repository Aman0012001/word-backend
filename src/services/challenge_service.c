#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// List challenges
ChallengeList *challenge_service_list(int limit, int offset) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT c.id, c.name, c.description, c.goal_type, c.goal_amount, "
           "c.start_date, c.end_date, c.is_active, c.is_public, "
           "(SELECT COUNT(*) FROM user_challenges WHERE challenge_id = c.id) "
           "as participants "
           "FROM challenges c "
           "WHERE c.is_public = TRUE "
           "ORDER BY c.created_at DESC "
           "LIMIT %d OFFSET %d",
           limit, offset);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return NULL;
  }

  int num_rows = mysql_num_rows(result);
  ChallengeList *list = malloc(sizeof(ChallengeList));
  if (!list) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  list->count = num_rows;
  list->challenges = calloc(num_rows, sizeof(Challenge));
  if (!list->challenges && num_rows > 0) {
    free(list);
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  MYSQL_ROW row;
  int i = 0;
  while ((row = mysql_fetch_row(result)) != NULL && i < num_rows) {
    list->challenges[i].id = atoi(row[0]);
    list->challenges[i].name = row[1] ? strdup(row[1]) : NULL;
    list->challenges[i].description = row[2] ? strdup(row[2]) : NULL;
    list->challenges[i].goal_type = row[3] ? strdup(row[3]) : NULL;
    list->challenges[i].goal_amount = atoi(row[4]);
    list->challenges[i].start_date = row[5] ? strdup(row[5]) : NULL;
    list->challenges[i].end_date = row[6] ? strdup(row[6]) : NULL;
    list->challenges[i].is_active = (row[7] && atoi(row[7]) == 1);
    list->challenges[i].is_public = (row[8] && atoi(row[8]) == 1);
    list->challenges[i].participants = atoi(row[9]);
    i++;
  }

  db_free_result(result);
  db_release_connection(conn);

  return list;
}

// Get challenge by ID
Challenge *challenge_service_get(int challenge_id) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT c.id, c.name, c.description, c.goal_type, c.goal_amount, "
           "c.start_date, c.end_date, c.is_active, c.is_public, "
           "(SELECT COUNT(*) FROM user_challenges WHERE challenge_id = c.id) "
           "as participants "
           "FROM challenges c "
           "WHERE c.id = %d LIMIT 1",
           challenge_id);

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

  Challenge *challenge = malloc(sizeof(Challenge));
  if (!challenge) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  challenge->id = atoi(row[0]);
  challenge->name = row[1] ? strdup(row[1]) : NULL;
  challenge->description = row[2] ? strdup(row[2]) : NULL;
  challenge->goal_type = row[3] ? strdup(row[3]) : NULL;
  challenge->goal_amount = atoi(row[4]);
  challenge->start_date = row[5] ? strdup(row[5]) : NULL;
  challenge->end_date = row[6] ? strdup(row[6]) : NULL;
  challenge->is_active = (row[7] && atoi(row[7]) == 1);
  challenge->is_public = (row[8] && atoi(row[8]) == 1);
  challenge->participants = atoi(row[9]);

  db_free_result(result);
  db_release_connection(conn);

  return challenge;
}

// Join a challenge
bool challenge_service_join(int user_id, int challenge_id) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return false;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "INSERT INTO user_challenges (user_id, challenge_id, progress) "
           "VALUES (%d, %d, 0) "
           "ON DUPLICATE KEY UPDATE progress = progress",
           user_id, challenge_id);

  bool success = db_execute(conn, query);
  db_release_connection(conn);

  return success;
}

// Get participant count
int challenge_service_get_participant_count(int challenge_id) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return 0;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT COUNT(*) FROM user_challenges WHERE challenge_id = %d",
           challenge_id);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return 0;
  }

  MYSQL_ROW row = mysql_fetch_row(result);
  int count = row ? atoi(row[0]) : 0;

  db_free_result(result);
  db_release_connection(conn);

  return count;
}

// Free challenge
void challenge_free(Challenge *challenge) {
  if (!challenge) {
    return;
  }

  free(challenge->name);
  free(challenge->description);
  free(challenge->goal_type);
  free(challenge->start_date);
  free(challenge->end_date);
  free(challenge);
}

// Free challenge list
void challenge_list_free(ChallengeList *list) {
  if (!list) {
    return;
  }

  for (int i = 0; i < list->count; i++) {
    free(list->challenges[i].name);
    free(list->challenges[i].description);
    free(list->challenges[i].goal_type);
    free(list->challenges[i].start_date);
    free(list->challenges[i].end_date);
  }

  free(list->challenges);
  free(list);
}

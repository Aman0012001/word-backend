#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// List notifications for a user
NotificationList *notification_service_list(int user_id, int limit,
                                            int offset) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "SELECT id, type, message, is_read, link, created_at "
           "FROM notifications "
           "WHERE user_id = %d "
           "ORDER BY created_at DESC "
           "LIMIT %d OFFSET %d",
           user_id, limit, offset);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return NULL;
  }

  int num_rows = mysql_num_rows(result);
  NotificationList *list = malloc(sizeof(NotificationList));
  if (!list) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  list->count = num_rows;
  list->notifications = calloc(num_rows, sizeof(Notification));
  if (!list->notifications && num_rows > 0) {
    free(list);
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  MYSQL_ROW row;
  int i = 0;
  while ((row = mysql_fetch_row(result)) != NULL && i < num_rows) {
    list->notifications[i].id = atoi(row[0]);
    list->notifications[i].type = row[1] ? strdup(row[1]) : NULL;
    list->notifications[i].message = row[2] ? strdup(row[2]) : NULL;
    list->notifications[i].is_read = (row[3] && atoi(row[3]) == 1);
    list->notifications[i].link = row[4] ? strdup(row[4]) : NULL;
    list->notifications[i].created_at = row[5] ? strdup(row[5]) : NULL;
    i++;
  }

  db_free_result(result);
  db_release_connection(conn);

  return list;
}

// Mark notification as read
bool notification_service_mark_read(int notification_id, int user_id) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return false;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(query, sizeof(query),
           "UPDATE notifications SET is_read = TRUE "
           "WHERE id = %d AND user_id = %d",
           notification_id, user_id);

  bool success = db_execute(conn, query);
  db_release_connection(conn);

  return success;
}

// Free notification
void notification_free(Notification *notification) {
  if (!notification) {
    return;
  }

  free(notification->type);
  free(notification->message);
  free(notification->link);
  free(notification->created_at);
  free(notification);
}

// Free notification list
void notification_list_free(NotificationList *list) {
  if (!list) {
    return;
  }

  for (int i = 0; i < list->count; i++) {
    free(list->notifications[i].type);
    free(list->notifications[i].message);
    free(list->notifications[i].link);
    free(list->notifications[i].created_at);
  }

  free(list->notifications);
  free(list);
}

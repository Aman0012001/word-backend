#include "controllers.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GET /notifications
void notification_list(struct mg_connection *c, struct mg_http_message *hm,
                       int user_id) {
  (void)hm; // Unused parameter

  // Get notifications from database
  NotificationList *list =
      notification_service_list(user_id, 50, 0); // Limit 50, offset 0
  if (!list) {
    HttpResponse *response = response_error(500, "Internal Server Error",
                                            "Failed to retrieve notifications");
    response_send(c, response);
    return;
  }

  // Create response data array
  cJSON *data = cJSON_CreateArray();

  for (int i = 0; i < list->count; i++) {
    cJSON *notification = cJSON_CreateObject();
    cJSON_AddNumberToObject(notification, "id", list->notifications[i].id);
    cJSON_AddStringToObject(
        notification, "type",
        list->notifications[i].type ? list->notifications[i].type : "");
    cJSON_AddStringToObject(
        notification, "message",
        list->notifications[i].message ? list->notifications[i].message : "");
    cJSON_AddBoolToObject(notification, "is_read",
                          list->notifications[i].is_read);
    cJSON_AddStringToObject(
        notification, "link",
        list->notifications[i].link ? list->notifications[i].link : "");
    cJSON_AddStringToObject(notification, "created_at",
                            list->notifications[i].created_at
                                ? list->notifications[i].created_at
                                : "");

    cJSON_AddItemToArray(data, notification);
  }

  notification_list_free(list);

  // Send success response
  HttpResponse *response =
      response_success(data, "Notifications retrieved successfully");
  response_send(c, response);
}

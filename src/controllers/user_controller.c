#include "controllers.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GET /user/profile
void user_get_profile(struct mg_connection *c, struct mg_http_message *hm,
                      int user_id) {
  (void)hm; // Unused parameter

  // Get user from database
  User *user = user_service_get_by_id(user_id);
  if (!user) {
    HttpResponse *response = response_error(404, "Not Found", "User not found");
    response_send(c, response);
    return;
  }

  // Create response data
  cJSON *data = cJSON_CreateObject();
  cJSON_AddNumberToObject(data, "id", user->id);
  cJSON_AddStringToObject(data, "username",
                          user->username ? user->username : "");
  cJSON_AddStringToObject(data, "email", user->email ? user->email : "");
  cJSON_AddStringToObject(data, "bio", user->bio ? user->bio : "");
  cJSON_AddStringToObject(data, "created_at",
                          user->created_at ? user->created_at : "");

  // Calculate initials
  char initials[3] = {0};
  if (user->username && strlen(user->username) > 0) {
    initials[0] = user->username[0];
    // Find second initial (first letter after space)
    const char *space = strchr(user->username, ' ');
    if (space && *(space + 1)) {
      initials[1] = *(space + 1);
    }
  }
  cJSON_AddStringToObject(data, "initials", initials);

  user_free(user);

  // Send success response
  HttpResponse *response =
      response_success(data, "Profile retrieved successfully");
  response_send(c, response);
}

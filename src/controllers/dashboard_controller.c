#include "controllers.h"
#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// GET /dashboard/stats
void dashboard_get_stats(struct mg_connection *c, struct mg_http_message *hm,
                         int user_id) {
  (void)hm; // Unused parameter

  DBConnection *conn = db_get_connection();
  if (!conn) {
    HttpResponse *response = response_error(500, "Internal Server Error",
                                            "Database connection failed");
    response_send(c, response);
    return;
  }

  // Get total plans (mock data for now - would need plans table)
  int totalPlans = 10;
  int totalWords = 50000;
  int activePlans = 5;
  int completedPlans = 3;

  // In a real implementation, you would query the database:
  // SELECT COUNT(*) FROM plans WHERE user_id = %d
  // SELECT SUM(word_count) FROM plans WHERE user_id = %d
  // etc.

  db_release_connection(conn);

  // Create response data
  cJSON *data = cJSON_CreateObject();
  cJSON_AddNumberToObject(data, "totalPlans", totalPlans);
  cJSON_AddNumberToObject(data, "totalWords", totalWords);
  cJSON_AddNumberToObject(data, "activePlans", activePlans);
  cJSON_AddNumberToObject(data, "completedPlans", completedPlans);

  // Send success response
  HttpResponse *response =
      response_success(data, "Dashboard stats retrieved successfully");
  response_send(c, response);
}

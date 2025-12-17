#include "controllers.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GET /challenges
void challenge_list(struct mg_connection *c, struct mg_http_message *hm) {
  (void)hm; // Unused parameter

  // Get challenges from database
  ChallengeList *list = challenge_service_list(50, 0); // Limit 50, offset 0
  if (!list) {
    HttpResponse *response = response_error(500, "Internal Server Error",
                                            "Failed to retrieve challenges");
    response_send(c, response);
    return;
  }

  // Create response data array
  cJSON *data = cJSON_CreateArray();

  for (int i = 0; i < list->count; i++) {
    cJSON *challenge = cJSON_CreateObject();
    cJSON_AddNumberToObject(challenge, "id", list->challenges[i].id);
    cJSON_AddStringToObject(challenge, "name",
                            list->challenges[i].name ? list->challenges[i].name
                                                     : "");
    cJSON_AddStringToObject(
        challenge, "description",
        list->challenges[i].description ? list->challenges[i].description : "");
    cJSON_AddStringToObject(challenge, "goal_type",
                            list->challenges[i].goal_type
                                ? list->challenges[i].goal_type
                                : "word_count");
    cJSON_AddNumberToObject(challenge, "goal_amount",
                            list->challenges[i].goal_amount);
    cJSON_AddNumberToObject(challenge, "participants",
                            list->challenges[i].participants);
    cJSON_AddStringToObject(
        challenge, "start_date",
        list->challenges[i].start_date ? list->challenges[i].start_date : "");
    cJSON_AddStringToObject(
        challenge, "end_date",
        list->challenges[i].end_date ? list->challenges[i].end_date : "");
    cJSON_AddBoolToObject(challenge, "is_active",
                          list->challenges[i].is_active);

    cJSON_AddItemToArray(data, challenge);
  }

  challenge_list_free(list);

  // Send success response
  HttpResponse *response =
      response_success(data, "Challenges retrieved successfully");
  response_send(c, response);
}

// GET /challenges/:id
void challenge_get(struct mg_connection *c, struct mg_http_message *hm,
                   int challenge_id) {
  (void)hm; // Unused parameter

  // Get challenge from database
  Challenge *challenge = challenge_service_get(challenge_id);
  if (!challenge) {
    HttpResponse *response =
        response_error(404, "Not Found", "Challenge not found");
    response_send(c, response);
    return;
  }

  // Create response data
  cJSON *data = cJSON_CreateObject();
  cJSON_AddNumberToObject(data, "id", challenge->id);
  cJSON_AddStringToObject(data, "name", challenge->name ? challenge->name : "");
  cJSON_AddStringToObject(data, "description",
                          challenge->description ? challenge->description : "");
  cJSON_AddStringToObject(data, "goal_type",
                          challenge->goal_type ? challenge->goal_type
                                               : "word_count");
  cJSON_AddNumberToObject(data, "goal_amount", challenge->goal_amount);
  cJSON_AddNumberToObject(data, "participants", challenge->participants);
  cJSON_AddNumberToObject(data, "participant_count", challenge->participants);
  cJSON_AddStringToObject(data, "start_date",
                          challenge->start_date ? challenge->start_date : "");
  cJSON_AddStringToObject(data, "end_date",
                          challenge->end_date ? challenge->end_date : "");
  cJSON_AddBoolToObject(data, "is_active", challenge->is_active);
  cJSON_AddBoolToObject(data, "is_public", challenge->is_public);

  challenge_free(challenge);

  // Send success response
  HttpResponse *response =
      response_success(data, "Challenge retrieved successfully");
  response_send(c, response);
}

// POST /challenges/join
void challenge_join(struct mg_connection *c, struct mg_http_message *hm,
                    int user_id) {
  // Parse JSON body
  char body[MAX_REQUEST_SIZE];
  snprintf(body, sizeof(body), "%.*s", (int)hm->body.len, hm->body.ptr);

  cJSON *json = json_parse(body);
  if (!json) {
    HttpResponse *response = response_error(400, "Bad Request", "Invalid JSON");
    response_send(c, response);
    return;
  }

  // Extract challenge_id
  int challenge_id = json_get_int(json, "challenge_id");
  cJSON_Delete(json);

  if (challenge_id <= 0) {
    HttpResponse *response =
        response_error(400, "Bad Request", "Valid challenge_id is required");
    response_send(c, response);
    return;
  }

  // Join challenge
  bool success = challenge_service_join(user_id, challenge_id);
  if (!success) {
    HttpResponse *response = response_error(500, "Internal Server Error",
                                            "Failed to join challenge");
    response_send(c, response);
    return;
  }

  // Create response data
  cJSON *data = cJSON_CreateObject();
  cJSON_AddStringToObject(data, "message", "Successfully joined challenge");
  cJSON_AddNumberToObject(data, "challenge_id", challenge_id);

  // Send success response
  HttpResponse *response =
      response_success(data, "Joined challenge successfully");
  response_send(c, response);
}

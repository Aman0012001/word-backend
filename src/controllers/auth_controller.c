#include "controllers.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// POST /auth/login
void auth_login(struct mg_connection *c, struct mg_http_message *hm) {
  // Parse JSON body
  char body[MAX_REQUEST_SIZE];
  snprintf(body, sizeof(body), "%.*s", (int)hm->body.len, hm->body.ptr);

  cJSON *json = json_parse(body);
  if (!json) {
    HttpResponse *response = response_error(400, "Bad Request", "Invalid JSON");
    response_send(c, response);
    return;
  }

  // Extract credentials
  const char *email = json_get_string(json, "email");
  const char *password = json_get_string(json, "password");

  if (!email || !password) {
    cJSON_Delete(json);
    HttpResponse *response =
        response_error(400, "Bad Request", "Email and password are required");
    response_send(c, response);
    return;
  }

  // Attempt login
  AuthResult *auth_result = auth_service_login(email, password);
  cJSON_Delete(json);

  if (!auth_result) {
    HttpResponse *response =
        response_error(401, "Unauthorized", "Invalid email or password");
    response_send(c, response);
    return;
  }

  // Create response data
  cJSON *data = cJSON_CreateObject();
  cJSON_AddNumberToObject(data, "user_id", auth_result->user_id);
  cJSON_AddStringToObject(data, "username", auth_result->username);
  cJSON_AddStringToObject(data, "email", auth_result->email);
  cJSON_AddStringToObject(data, "token", auth_result->token);

  auth_result_free(auth_result);

  // Send success response
  HttpResponse *response = response_success(data, "Login successful");
  response_send(c, response);
}

// POST /auth/register
void auth_register(struct mg_connection *c, struct mg_http_message *hm) {
  // Parse JSON body
  char body[MAX_REQUEST_SIZE];
  snprintf(body, sizeof(body), "%.*s", (int)hm->body.len, hm->body.ptr);

  cJSON *json = json_parse(body);
  if (!json) {
    HttpResponse *response = response_error(400, "Bad Request", "Invalid JSON");
    response_send(c, response);
    return;
  }

  // Extract registration data
  const char *username = json_get_string(json, "username");
  const char *email = json_get_string(json, "email");
  const char *password = json_get_string(json, "password");

  if (!username || !email || !password) {
    cJSON_Delete(json);
    HttpResponse *response = response_error(
        400, "Bad Request", "Username, email, and password are required");
    response_send(c, response);
    return;
  }

  // Validate password length
  if (strlen(password) < 6) {
    cJSON_Delete(json);
    HttpResponse *response = response_error(
        400, "Bad Request", "Password must be at least 6 characters");
    response_send(c, response);
    return;
  }

  // Attempt registration
  bool success = auth_service_register(username, email, password);
  cJSON_Delete(json);

  if (!success) {
    HttpResponse *response =
        response_error(400, "Bad Request",
                       "Registration failed. Email may already be in use.");
    response_send(c, response);
    return;
  }

  // Send success response
  cJSON *data = cJSON_CreateObject();
  cJSON_AddStringToObject(data, "message", "Account created successfully");

  HttpResponse *response = response_success(data, "Registration successful");
  response_send(c, response);
}

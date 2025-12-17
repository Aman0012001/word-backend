#include "config.h"
#include "utils.h"
#include <mongoose.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


extern Config g_config;

// Create HTTP response
HttpResponse *response_create(int status_code, const char *content_type,
                              const char *body) {
  HttpResponse *response = malloc(sizeof(HttpResponse));
  if (!response) {
    return NULL;
  }

  response->status_code = status_code;
  response->content_type =
      content_type ? strdup(content_type) : strdup("text/plain");
  response->body = body ? strdup(body) : strdup("");
  response->body_len = strlen(response->body);

  return response;
}

// Create JSON response
HttpResponse *response_json(int status_code, cJSON *json) {
  if (!json) {
    return response_error(500, "Internal Server Error",
                          "Failed to create JSON response");
  }

  char *json_str = cJSON_PrintUnformatted(json);
  cJSON_Delete(json);

  if (!json_str) {
    return response_error(500, "Internal Server Error",
                          "Failed to serialize JSON");
  }

  HttpResponse *response =
      response_create(status_code, "application/json", json_str);
  free(json_str);

  return response;
}

// Create success response
HttpResponse *response_success(cJSON *data, const char *message) {
  cJSON *json = json_create_success(data, message ? message : "Success");
  return response_json(200, json);
}

// Create error response
HttpResponse *response_error(int status_code, const char *error,
                             const char *message) {
  cJSON *json = json_create_error(error, message);
  return response_json(status_code, json);
}

// Free response
void response_free(HttpResponse *response) {
  if (!response) {
    return;
  }

  free(response->content_type);
  free(response->body);
  free(response);
}

// Send response via Mongoose
void response_send(struct mg_connection *c, HttpResponse *response) {
  if (!c || !response) {
    return;
  }

  // Send HTTP response with CORS headers
  mg_printf(c,
            "HTTP/1.1 %d %s\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %zu\r\n"
            "Access-Control-Allow-Origin: %s\r\n"
            "Access-Control-Allow-Methods: GET, POST, PUT, DELETE, OPTIONS\r\n"
            "Access-Control-Allow-Headers: Content-Type, Authorization\r\n"
            "Access-Control-Max-Age: 86400\r\n"
            "\r\n"
            "%s",
            response->status_code,
            response->status_code == 200   ? "OK"
            : response->status_code == 201 ? "Created"
            : response->status_code == 400 ? "Bad Request"
            : response->status_code == 401 ? "Unauthorized"
            : response->status_code == 404 ? "Not Found"
            : response->status_code == 500 ? "Internal Server Error"
                                           : "Unknown",
            response->content_type, response->body_len, g_config.cors_origin,
            response->body);

  response_free(response);
}

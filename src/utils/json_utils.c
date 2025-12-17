#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create JSON response object
cJSON *json_create_response(bool success, const char *message) {
  cJSON *root = cJSON_CreateObject();
  cJSON_AddBoolToObject(root, "success", success);
  if (message) {
    cJSON_AddStringToObject(root, "message", message);
  }
  return root;
}

// Create JSON error response
cJSON *json_create_error(const char *error, const char *message) {
  cJSON *root = json_create_response(false, message);
  if (error) {
    cJSON_AddStringToObject(root, "error", error);
  }
  return root;
}

// Create JSON success response with data
cJSON *json_create_success(cJSON *data, const char *message) {
  cJSON *root = json_create_response(true, message);
  if (data) {
    cJSON_AddItemToObject(root, "data", data);
  }
  return root;
}

// Parse JSON from string
cJSON *json_parse(const char *json_str) {
  if (!json_str) {
    return NULL;
  }
  return cJSON_Parse(json_str);
}

// Get string value from JSON object
const char *json_get_string(cJSON *json, const char *key) {
  if (!json || !key) {
    return NULL;
  }

  cJSON *item = cJSON_GetObjectItem(json, key);
  if (!item || !cJSON_IsString(item)) {
    return NULL;
  }

  return item->valuestring;
}

// Get integer value from JSON object
int json_get_int(cJSON *json, const char *key) {
  if (!json || !key) {
    return 0;
  }

  cJSON *item = cJSON_GetObjectItem(json, key);
  if (!item || !cJSON_IsNumber(item)) {
    return 0;
  }

  return item->valueint;
}

// Get boolean value from JSON object
bool json_get_bool(cJSON *json, const char *key) {
  if (!json || !key) {
    return false;
  }

  cJSON *item = cJSON_GetObjectItem(json, key);
  if (!item || !cJSON_IsBool(item)) {
    return false;
  }

  return cJSON_IsTrue(item);
}

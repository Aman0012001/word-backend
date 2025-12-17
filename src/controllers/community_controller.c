#include "controllers.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GET /community
void community_list(struct mg_connection *c, struct mg_http_message *hm) {
  (void)hm; // Unused parameter

  // Get community posts from database
  CommunityPostList *list = community_service_list(50, 0); // Limit 50, offset 0
  if (!list) {
    HttpResponse *response = response_error(
        500, "Internal Server Error", "Failed to retrieve community posts");
    response_send(c, response);
    return;
  }

  // Create response data array
  cJSON *data = cJSON_CreateArray();

  for (int i = 0; i < list->count; i++) {
    cJSON *post = cJSON_CreateObject();
    cJSON_AddNumberToObject(post, "id", list->posts[i].id);
    cJSON_AddStringToObject(post, "author",
                            list->posts[i].author ? list->posts[i].author : "");
    cJSON_AddStringToObject(post, "title",
                            list->posts[i].title ? list->posts[i].title : "");
    cJSON_AddStringToObject(
        post, "content", list->posts[i].content ? list->posts[i].content : "");
    cJSON_AddNumberToObject(post, "likes", list->posts[i].likes);
    cJSON_AddNumberToObject(post, "comments", list->posts[i].comments);
    cJSON_AddStringToObject(
        post, "created_at",
        list->posts[i].created_at ? list->posts[i].created_at : "");

    cJSON_AddItemToArray(data, post);
  }

  community_post_list_free(list);

  // Send success response
  HttpResponse *response =
      response_success(data, "Community posts retrieved successfully");
  response_send(c, response);
}

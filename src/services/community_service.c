#include "database.h"
#include "services.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// List community posts
CommunityPostList *community_service_list(int limit, int offset) {
  DBConnection *conn = db_get_connection();
  if (!conn) {
    return NULL;
  }

  char query[MAX_QUERY_SIZE];
  snprintf(
      query, sizeof(query),
      "SELECT cp.id, u.username as author, cp.title, cp.content, cp.likes, "
      "(SELECT COUNT(*) FROM community_posts) as comments, cp.created_at "
      "FROM community_posts cp "
      "JOIN users u ON cp.user_id = u.id "
      "ORDER BY cp.created_at DESC "
      "LIMIT %d OFFSET %d",
      limit, offset);

  MYSQL_RES *result = db_query(conn, query);
  if (!result) {
    db_release_connection(conn);
    return NULL;
  }

  int num_rows = mysql_num_rows(result);
  CommunityPostList *list = malloc(sizeof(CommunityPostList));
  if (!list) {
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  list->count = num_rows;
  list->posts = calloc(num_rows, sizeof(CommunityPost));
  if (!list->posts && num_rows > 0) {
    free(list);
    db_free_result(result);
    db_release_connection(conn);
    return NULL;
  }

  MYSQL_ROW row;
  int i = 0;
  while ((row = mysql_fetch_row(result)) != NULL && i < num_rows) {
    list->posts[i].id = atoi(row[0]);
    list->posts[i].author = row[1] ? strdup(row[1]) : NULL;
    list->posts[i].title = row[2] ? strdup(row[2]) : NULL;
    list->posts[i].content = row[3] ? strdup(row[3]) : NULL;
    list->posts[i].likes = atoi(row[4]);
    list->posts[i].comments = atoi(row[5]);
    list->posts[i].created_at = row[6] ? strdup(row[6]) : NULL;
    i++;
  }

  db_free_result(result);
  db_release_connection(conn);

  return list;
}

// Free community post
void community_post_free(CommunityPost *post) {
  if (!post) {
    return;
  }

  free(post->author);
  free(post->title);
  free(post->content);
  free(post->created_at);
  free(post);
}

// Free community post list
void community_post_list_free(CommunityPostList *list) {
  if (!list) {
    return;
  }

  for (int i = 0; i < list->count; i++) {
    free(list->posts[i].author);
    free(list->posts[i].title);
    free(list->posts[i].content);
    free(list->posts[i].created_at);
  }

  free(list->posts);
  free(list);
}

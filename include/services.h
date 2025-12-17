#ifndef SERVICES_H
#define SERVICES_H

#include <cjson/cJSON.h>
#include <stdbool.h>


// ============================================================================
// Auth Service
// ============================================================================

typedef struct {
  int user_id;
  char *username;
  char *email;
  char *token;
} AuthResult;

AuthResult *auth_service_login(const char *email, const char *password);
bool auth_service_register(const char *username, const char *email,
                           const char *password);
void auth_result_free(AuthResult *result);

// ============================================================================
// User Service
// ============================================================================

typedef struct {
  int id;
  char *username;
  char *email;
  char *bio;
  char *created_at;
} User;

User *user_service_get_by_id(int user_id);
User *user_service_get_by_email(const char *email);
bool user_service_update_profile(int user_id, const char *username,
                                 const char *bio);
void user_free(User *user);

// ============================================================================
// Challenge Service
// ============================================================================

typedef struct {
  int id;
  char *name;
  char *description;
  char *goal_type;
  int goal_amount;
  int participants;
  char *start_date;
  char *end_date;
  bool is_active;
  bool is_public;
} Challenge;

typedef struct {
  Challenge *challenges;
  int count;
} ChallengeList;

ChallengeList *challenge_service_list(int limit, int offset);
Challenge *challenge_service_get(int challenge_id);
bool challenge_service_join(int user_id, int challenge_id);
int challenge_service_get_participant_count(int challenge_id);
void challenge_free(Challenge *challenge);
void challenge_list_free(ChallengeList *list);

// ============================================================================
// Community Service
// ============================================================================

typedef struct {
  int id;
  char *author;
  char *title;
  char *content;
  int likes;
  int comments;
  char *created_at;
} CommunityPost;

typedef struct {
  CommunityPost *posts;
  int count;
} CommunityPostList;

CommunityPostList *community_service_list(int limit, int offset);
void community_post_free(CommunityPost *post);
void community_post_list_free(CommunityPostList *list);

// ============================================================================
// Notification Service
// ============================================================================

typedef struct {
  int id;
  char *type;
  char *message;
  bool is_read;
  char *link;
  char *created_at;
} Notification;

typedef struct {
  Notification *notifications;
  int count;
} NotificationList;

NotificationList *notification_service_list(int user_id, int limit, int offset);
bool notification_service_mark_read(int notification_id, int user_id);
void notification_free(Notification *notification);
void notification_list_free(NotificationList *list);

#endif // SERVICES_H

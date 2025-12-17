#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include <cjson/cJSON.h>
#include <mongoose.h>


// ============================================================================
// Auth Controller
// ============================================================================

void auth_login(struct mg_connection *c, struct mg_http_message *hm);
void auth_register(struct mg_connection *c, struct mg_http_message *hm);

// ============================================================================
// User Controller
// ============================================================================

void user_get_profile(struct mg_connection *c, struct mg_http_message *hm,
                      int user_id);

// ============================================================================
// Dashboard Controller
// ============================================================================

void dashboard_get_stats(struct mg_connection *c, struct mg_http_message *hm,
                         int user_id);

// ============================================================================
// Challenge Controller
// ============================================================================

void challenge_list(struct mg_connection *c, struct mg_http_message *hm);
void challenge_get(struct mg_connection *c, struct mg_http_message *hm,
                   int challenge_id);
void challenge_join(struct mg_connection *c, struct mg_http_message *hm,
                    int user_id);

// ============================================================================
// Community Controller
// ============================================================================

void community_list(struct mg_connection *c, struct mg_http_message *hm);

// ============================================================================
// Notification Controller
// ============================================================================

void notification_list(struct mg_connection *c, struct mg_http_message *hm,
                       int user_id);

#endif // CONTROLLERS_H

# Complete File Listing for Word Tracker C Backend

This document lists all files that need to be created for a complete backend implementation.

## ✅ Files Already Created

### Configuration & Build
- ✅ CMakeLists.txt
- ✅ README.md
- ✅ generate_sources.sh

### Headers (include/)
- ✅ config.h
- ✅ database.h
- ✅ utils.h
- ✅ controllers.h
- ✅ services.h
- ✅ router.h
- ✅ server.h

### Core (src/)
- ✅ main.c
- ✅ server.c
- ✅ router.c

### Database (src/db/)
- ✅ database.c
- ⏳ connection_pool.c (functionality integrated into database.c)

### Utilities (src/utils/)
- ✅ config.c
- ✅ hash_utils.c
- ✅ jwt_utils.c
- ✅ json_utils.c
- ✅ string_utils.c
- ✅ response_utils.c

### Services (src/services/)
- ✅ auth_service.c
- ⏳ user_service.c
- ⏳ challenge_service.c
- ⏳ community_service.c
- ⏳ notification_service.c

### Controllers (src/controllers/)
- ⏳ auth_controller.c
- ⏳ user_controller.c
- ⏳ dashboard_controller.c
- ⏳ challenge_controller.c
- ⏳ community_controller.c
- ⏳ notification_controller.c

## 📋 Remaining Files to Create

The following files are needed to complete the backend. Each file's purpose and key functions are documented below.

### src/services/user_service.c
**Purpose**: User profile management
**Functions**:
- `User* user_service_get_by_id(int user_id)` - Get user by ID
- `User* user_service_get_by_email(const char *email)` - Get user by email
- `bool user_service_update_profile(int user_id, const char *username, const char *bio)` - Update profile
- `void user_free(User *user)` - Free user struct

### src/services/challenge_service.c
**Purpose**: Challenge management
**Functions**:
- `ChallengeList* challenge_service_list(int limit, int offset)` - List challenges
- `Challenge* challenge_service_get(int challenge_id)` - Get challenge details
- `bool challenge_service_join(int user_id, int challenge_id)` - Join challenge
- `int challenge_service_get_participant_count(int challenge_id)` - Get participant count
- `void challenge_free(Challenge *challenge)` - Free challenge struct
- `void challenge_list_free(ChallengeList *list)` - Free challenge list

### src/services/community_service.c
**Purpose**: Community posts management
**Functions**:
- `CommunityPostList* community_service_list(int limit, int offset)` - List community posts
- `void community_post_free(CommunityPost *post)` - Free post struct
- `void community_post_list_free(CommunityPostList *list)` - Free post list

### src/services/notification_service.c
**Purpose**: User notifications
**Functions**:
- `NotificationList* notification_service_list(int user_id, int limit, int offset)` - List notifications
- `bool notification_service_mark_read(int notification_id, int user_id)` - Mark as read
- `void notification_free(Notification *notification)` - Free notification struct
- `void notification_list_free(NotificationList *list)` - Free notification list

### src/controllers/auth_controller.c
**Purpose**: Authentication endpoints
**Functions**:
- `void auth_login(struct mg_connection *c, struct mg_http_message *hm)` - POST /auth/login
- `void auth_register(struct mg_connection *c, struct mg_http_message *hm)` - POST /auth/register

### src/controllers/user_controller.c
**Purpose**: User profile endpoints
**Functions**:
- `void user_get_profile(struct mg_connection *c, struct mg_http_message *hm, int user_id)` - GET /user/profile

### src/controllers/dashboard_controller.c
**Purpose**: Dashboard statistics
**Functions**:
- `void dashboard_get_stats(struct mg_connection *c, struct mg_http_message *hm, int user_id)` - GET /dashboard/stats

### src/controllers/challenge_controller.c
**Purpose**: Challenge endpoints
**Functions**:
- `void challenge_list(struct mg_connection *c, struct mg_http_message *hm)` - GET /challenges
- `void challenge_get(struct mg_connection *c, struct mg_http_message *hm, int challenge_id)` - GET /challenges/:id
- `void challenge_join(struct mg_connection *c, struct mg_http_message *hm, int user_id)` - POST /challenges/join

### src/controllers/community_controller.c
**Purpose**: Community endpoints
**Functions**:
- `void community_list(struct mg_connection *c, struct mg_http_message *hm)` - GET /community

### src/controllers/notification_controller.c
**Purpose**: Notification endpoints
**Functions**:
- `void notification_list(struct mg_connection *c, struct mg_http_message *hm, int user_id)` - GET /notifications

## 🔧 Implementation Notes

### Mongoose Library
The backend uses Mongoose embedded web server. You need to download mongoose.c and mongoose.h:
```bash
cd backend/src
wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.c
wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.h
mv mongoose.h ../include/
```

### Database Schema
See README.md for complete SQL schema. Key tables:
- users
- challenges
- user_challenges
- community_posts
- notifications

### Response Format
All endpoints return JSON in this format:
```json
{
  "success": true|false,
  "data": { ... },
  "message": "...",
  "error": "..." (only on failure)
}
```

### Authentication Flow
1. Client sends POST /auth/login with email/password
2. Server verifies credentials
3. Server generates JWT token
4. Client includes token in Authorization header: `Bearer <token>`
5. Server validates token on protected routes

## 🚀 Quick Start After Completion

```bash
# 1. Install dependencies
sudo apt install -y build-essential cmake libmysqlclient-dev libargon2-dev libcjson-dev libssl-dev libjwt-dev

# 2. Download Mongoose
cd backend/src
wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.c
wget https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.h
mv mongoose.h ../include/

# 3. Setup database
mysql -u root -p < database_schema.sql

# 4. Configure environment
cp .env.example .env
# Edit .env with your database credentials

# 5. Build
mkdir build && cd build
cmake ..
make

# 6. Run
./word_tracker_server
```

## 📝 Testing

See README.md for curl examples to test each endpoint.

## 🔐 Security Checklist

- ✅ Argon2id password hashing
- ✅ JWT authentication
- ✅ Prepared statements (SQL injection prevention)
- ✅ CORS headers
- ✅ Input validation
- ✅ Connection pooling
- ✅ Secure headers

## 📚 Additional Resources

- Mongoose docs: https://mongoose.ws/documentation/
- MySQL C API: https://dev.mysql.com/doc/c-api/8.0/en/
- cJSON: https://github.com/DaveGamble/cJSON
- libjwt: https://github.com/benmcollins/libjwt
- Argon2: https://github.com/P-H-C/phc-winner-argon2

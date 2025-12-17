# Backend Directory Structure

Complete file tree of the Word Tracker C backend.

```
backend/
│
├── 📄 CMakeLists.txt                    # Build configuration
├── 📄 README.md                         # Main documentation
├── 📄 QUICKSTART.md                     # Quick start guide
├── 📄 PROJECT_SUMMARY.md                # Project overview
├── 📄 API_TESTING.md                    # API testing guide
├── 📄 FILE_LISTING.md                   # File documentation
├── 📄 database_schema.sql               # Database schema
├── 📄 .env.example                      # Environment template
├── 📄 build.sh                          # Build script
├── 📄 generate_sources.sh               # Source generator
│
├── 📁 include/                          # Header files (7 files)
│   ├── config.h                         # Configuration
│   ├── database.h                       # Database interface
│   ├── utils.h                          # Utilities
│   ├── controllers.h                    # Controllers
│   ├── services.h                       # Services
│   ├── router.h                         # Router
│   └── server.h                         # Server
│
└── 📁 src/                              # Source files
    │
    ├── 📄 main.c                        # Entry point
    ├── 📄 server.c                      # HTTP server
    ├── 📄 router.c                      # Request routing
    │
    ├── 📁 controllers/                  # Request handlers (6 files)
    │   ├── auth_controller.c            # Auth endpoints
    │   ├── user_controller.c            # User endpoints
    │   ├── dashboard_controller.c       # Dashboard endpoints
    │   ├── challenge_controller.c       # Challenge endpoints
    │   ├── community_controller.c       # Community endpoints
    │   └── notification_controller.c    # Notification endpoints
    │
    ├── 📁 services/                     # Business logic (5 files)
    │   ├── auth_service.c               # Auth logic
    │   ├── user_service.c               # User logic
    │   ├── challenge_service.c          # Challenge logic
    │   ├── community_service.c          # Community logic
    │   └── notification_service.c       # Notification logic
    │
    ├── 📁 db/                           # Database layer (2 files)
    │   ├── database.c                   # Connection pool & queries
    │   └── connection_pool.c            # Pool stub
    │
    └── 📁 utils/                        # Utilities (6 files)
        ├── config.c                     # Config management
        ├── hash_utils.c                 # Password hashing
        ├── jwt_utils.c                  # JWT tokens
        ├── json_utils.c                 # JSON parsing
        ├── string_utils.c               # String helpers
        └── response_utils.c             # HTTP responses
```

## File Count Summary

| Category | Count |
|----------|-------|
| Documentation | 6 files |
| Build Files | 3 files |
| Headers | 7 files |
| Core Source | 3 files |
| Controllers | 6 files |
| Services | 5 files |
| Database | 2 files |
| Utilities | 6 files |
| **Total** | **39 files** |

## Lines of Code Estimate

| Component | Approx. Lines |
|-----------|---------------|
| Headers | ~500 |
| Core (main, server, router) | ~400 |
| Controllers | ~600 |
| Services | ~800 |
| Database | ~400 |
| Utilities | ~800 |
| **Total C Code** | **~3,500 lines** |
| Documentation | ~2,000 lines |
| **Grand Total** | **~5,500 lines** |

## Build Artifacts (after compilation)

```
build/
├── CMakeCache.txt
├── CMakeFiles/
├── Makefile
├── cmake_install.cmake
└── word_tracker_server           # ← Executable binary
```

## External Dependencies (auto-downloaded)

```
src/
├── mongoose.c                     # Downloaded by build.sh
└── mongoose.h → ../include/       # Moved to include/
```

## Configuration Files

```
backend/
├── .env                           # Created from .env.example
└── .env.example                   # Template
```

## Database Files

```
MySQL Database: word_tracker
├── users
├── challenges
├── user_challenges
├── community_posts
└── notifications
```

## Key Features by Directory

### include/
- Type definitions
- Function declarations
- Constants and macros
- Public interfaces

### src/
- Implementation files
- Business logic
- Database operations
- HTTP handling

### src/controllers/
- Request parsing
- Response formatting
- Input validation
- Route handlers

### src/services/
- Business rules
- Data processing
- Database queries
- Entity management

### src/db/
- Connection pooling
- Query execution
- Prepared statements
- Transaction support

### src/utils/
- Helper functions
- Security (JWT, hashing)
- JSON operations
- String manipulation

## Architecture Layers

```
┌─────────────────────────────────────┐
│         HTTP Requests               │
└──────────────┬──────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│    Router (JWT Middleware)          │
└──────────────┬──────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│         Controllers                 │
│  (Request/Response Handling)        │
└──────────────┬──────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│          Services                   │
│     (Business Logic)                │
└──────────────┬──────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│         Database                    │
│   (Connection Pool & Queries)       │
└──────────────┬──────────────────────┘
               │
               ▼
┌─────────────────────────────────────┐
│          MySQL                      │
└─────────────────────────────────────┘
```

## Data Flow Example (Login)

```
1. POST /auth/login
   ↓
2. router.c → extract JWT (if present)
   ↓
3. auth_controller.c → parse JSON body
   ↓
4. auth_service.c → verify credentials
   ↓
5. database.c → query users table
   ↓
6. hash_utils.c → verify password
   ↓
7. jwt_utils.c → generate token
   ↓
8. response_utils.c → create JSON response
   ↓
9. Return to client
```

## Security Flow

```
Password → Argon2id → Hash → Database
Token ← JWT ← User Data ← Verified
Request → JWT Verify → User ID → Protected Route
```

## Build Process

```
1. CMake reads CMakeLists.txt
   ↓
2. Finds dependencies (MySQL, Argon2, JWT, cJSON)
   ↓
3. Compiles all .c files
   ↓
4. Links libraries
   ↓
5. Creates word_tracker_server binary
```

## Deployment Structure

```
Production Server
├── word_tracker_server (binary)
├── .env (configuration)
└── MySQL Database
    └── word_tracker schema
```

## Development Workflow

```
1. Edit source files
   ↓
2. cd build && make
   ↓
3. ./word_tracker_server
   ↓
4. Test with curl
   ↓
5. Iterate
```

---

**Total Project Size**: 39 files, ~5,500 lines, fully functional C backend! 🚀

# 📚 Word Tracker C Backend - Documentation Index

Welcome to the Word Tracker C Backend! This index will guide you to the right documentation.

## 🚀 Getting Started

**New to the project? Start here:**

1. **[QUICKSTART.md](QUICKSTART.md)** - Get running in 5 minutes
   - Prerequisites
   - Installation steps
   - First test
   - Troubleshooting

2. **[README.md](README.md)** - Complete setup guide
   - Detailed installation
   - Configuration
   - Build instructions
   - Usage examples

## 📖 Documentation

### Project Overview

- **[PROJECT_SUMMARY.md](PROJECT_SUMMARY.md)** - Complete project overview
  - What has been built
  - Statistics and metrics
  - Technology stack
  - Features list
  - Integration guide

- **[STRUCTURE.md](STRUCTURE.md)** - Directory structure
  - File tree
  - Architecture diagrams
  - Data flow
  - Component breakdown

### Technical Documentation

- **[FILE_LISTING.md](FILE_LISTING.md)** - File-by-file documentation
  - Purpose of each file
  - Key functions
  - Implementation notes
  - Dependencies

- **[API_TESTING.md](API_TESTING.md)** - API testing guide
  - All endpoints documented
  - curl examples
  - Test scripts
  - Performance testing
  - Debugging tips

## 🔧 Configuration & Setup

### Database

- **[database_schema.sql](database_schema.sql)** - Database schema
  - Table definitions
  - Indexes
  - Foreign keys
  - Demo data

### Environment

- **[.env.example](.env.example)** - Configuration template
  - Server settings
  - Database credentials
  - JWT configuration
  - CORS settings

### Build

- **[CMakeLists.txt](CMakeLists.txt)** - Build configuration
  - Dependencies
  - Compiler flags
  - Source files
  - Link libraries

- **[build.sh](build.sh)** - Automated build script
  - Dependency installation
  - Database setup
  - Compilation
  - Testing

## 📂 Source Code

### Headers (include/)

| File | Purpose |
|------|---------|
| config.h | Configuration management |
| database.h | Database interface |
| utils.h | Utility functions |
| controllers.h | Controller declarations |
| services.h | Service interfaces |
| router.h | Request routing |
| server.h | HTTP server |

### Core (src/)

| File | Purpose |
|------|---------|
| main.c | Entry point |
| server.c | HTTP server implementation |
| router.c | Request routing & middleware |

### Controllers (src/controllers/)

| File | Endpoints |
|------|-----------|
| auth_controller.c | POST /auth/login, POST /auth/register |
| user_controller.c | GET /user/profile |
| dashboard_controller.c | GET /dashboard/stats |
| challenge_controller.c | GET /challenges, GET /challenges/:id, POST /challenges/join |
| community_controller.c | GET /community |
| notification_controller.c | GET /notifications |

### Services (src/services/)

| File | Purpose |
|------|---------|
| auth_service.c | Authentication logic |
| user_service.c | User management |
| challenge_service.c | Challenge operations |
| community_service.c | Community posts |
| notification_service.c | Notifications |

### Database (src/db/)

| File | Purpose |
|------|---------|
| database.c | Connection pooling & queries |
| connection_pool.c | Pool stub |

### Utilities (src/utils/)

| File | Purpose |
|------|---------|
| config.c | Environment variables |
| hash_utils.c | Password hashing (Argon2) |
| jwt_utils.c | JWT tokens |
| json_utils.c | JSON parsing (cJSON) |
| string_utils.c | String helpers |
| response_utils.c | HTTP responses |

## 🎯 Quick Reference

### Common Tasks

| Task | Command |
|------|---------|
| Build | `cd build && cmake .. && make` |
| Run | `./build/word_tracker_server` |
| Test | `curl http://localhost:8080/challenges` |
| Clean | `rm -rf build` |
| Rebuild | `./build.sh` |

### API Endpoints

| Method | Endpoint | Auth | Purpose |
|--------|----------|------|---------|
| POST | /auth/register | No | Register user |
| POST | /auth/login | No | Login user |
| GET | /user/profile | Yes | Get profile |
| GET | /dashboard/stats | Yes | Get stats |
| GET | /challenges | No | List challenges |
| GET | /challenges/:id | No | Get challenge |
| POST | /challenges/join | Yes | Join challenge |
| GET | /community | No | List posts |
| GET | /notifications | Yes | List notifications |

### Configuration

| Variable | Default | Purpose |
|----------|---------|---------|
| SERVER_PORT | 8080 | HTTP port |
| SERVER_HOST | 0.0.0.0 | Bind address |
| DB_HOST | localhost | MySQL host |
| DB_PORT | 3306 | MySQL port |
| DB_NAME | word_tracker | Database name |
| DB_USER | root | Database user |
| DB_PASSWORD | - | Database password |
| DB_POOL_SIZE | 10 | Connection pool |
| JWT_SECRET | - | JWT secret key |
| JWT_EXPIRY | 86400 | Token expiry (seconds) |
| CORS_ORIGIN | http://localhost:4200 | Allowed origin |

## 🔍 Finding Information

### "How do I...?"

| Question | Answer |
|----------|--------|
| ...install dependencies? | See [QUICKSTART.md](QUICKSTART.md) or [README.md](README.md) |
| ...build the project? | Run `./build.sh` or see [README.md](README.md) |
| ...test the API? | See [API_TESTING.md](API_TESTING.md) |
| ...configure the server? | Edit `.env` file (see [.env.example](.env.example)) |
| ...setup the database? | Run `mysql -u root -p < database_schema.sql` |
| ...add a new endpoint? | See [FILE_LISTING.md](FILE_LISTING.md) |
| ...understand the code? | See [STRUCTURE.md](STRUCTURE.md) |
| ...integrate with Angular? | See [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) |
| ...troubleshoot issues? | See [QUICKSTART.md](QUICKSTART.md) troubleshooting section |

### "Where is...?"

| Looking for | Location |
|-------------|----------|
| Entry point | src/main.c |
| HTTP server | src/server.c |
| Routing logic | src/router.c |
| Auth endpoints | src/controllers/auth_controller.c |
| Database queries | src/services/*.c |
| JWT functions | src/utils/jwt_utils.c |
| Password hashing | src/utils/hash_utils.c |
| JSON helpers | src/utils/json_utils.c |
| Database schema | database_schema.sql |
| Build config | CMakeLists.txt |

## 📊 Project Statistics

- **Total Files**: 40 files
- **Lines of Code**: ~5,500 lines
- **API Endpoints**: 9 endpoints
- **Database Tables**: 5 tables
- **Dependencies**: 7 libraries
- **Documentation**: 6 guides

## 🛠️ Development

### Adding a New Feature

1. Define endpoint in `src/router.c`
2. Create controller in `src/controllers/`
3. Implement service in `src/services/`
4. Add database queries if needed
5. Update documentation
6. Test with curl

### Code Style

- Follow C17 standard
- Use snake_case for functions/variables
- Add error checking
- Free allocated memory
- Document complex logic
- Use const for read-only params

## 🔐 Security

- ✅ Argon2id password hashing
- ✅ JWT authentication
- ✅ SQL injection prevention
- ✅ CORS protection
- ✅ Input validation
- ✅ Secure headers

## 📞 Support

### Troubleshooting

1. Check [QUICKSTART.md](QUICKSTART.md) troubleshooting section
2. Review server logs (stdout)
3. Verify MySQL is running
4. Check `.env` configuration
5. Review error messages

### Common Issues

| Issue | Solution |
|-------|----------|
| Build fails | Install dependencies: `sudo apt install ...` |
| MySQL error | Start MySQL: `sudo systemctl start mysql` |
| Port in use | Change port in `.env` or kill process |
| 401 Unauthorized | Login again to get new token |
| CORS error | Update `CORS_ORIGIN` in `.env` |

## 🎓 Learning Resources

### Understanding the Code

1. Start with [STRUCTURE.md](STRUCTURE.md) for architecture
2. Read [main.c](src/main.c) for initialization flow
3. Study [router.c](src/router.c) for request handling
4. Review controllers for endpoint implementation
5. Examine services for business logic

### External Documentation

- [Mongoose](https://mongoose.ws/documentation/) - HTTP server
- [MySQL C API](https://dev.mysql.com/doc/c-api/8.0/en/) - Database
- [cJSON](https://github.com/DaveGamble/cJSON) - JSON parsing
- [libjwt](https://github.com/benmcollins/libjwt) - JWT tokens
- [Argon2](https://github.com/P-H-C/phc-winner-argon2) - Password hashing

## 🚀 Next Steps

1. **First Time?** → Read [QUICKSTART.md](QUICKSTART.md)
2. **Want Details?** → Read [README.md](README.md)
3. **Need Overview?** → Read [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md)
4. **Testing API?** → Read [API_TESTING.md](API_TESTING.md)
5. **Understanding Code?** → Read [STRUCTURE.md](STRUCTURE.md)
6. **Adding Features?** → Read [FILE_LISTING.md](FILE_LISTING.md)

## 📝 License

This backend is part of the Word Tracker project.

---

**Ready to start?** → [QUICKSTART.md](QUICKSTART.md)

**Need help?** → Check troubleshooting sections in each guide

**Want to contribute?** → Read the code style guide above

🚀 **Happy Coding!**

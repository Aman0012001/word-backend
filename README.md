# Word Tracker Backend - Pure C Implementation

A high-performance backend server written in pure C for the Word Tracker Angular frontend.

## Tech Stack

- **Language**: C (C17)
- **HTTP Server**: Mongoose (embedded web server)
- **Database**: MySQL
- **Authentication**: JWT
- **Password Hashing**: Argon2
- **JSON**: cJSON
- **Build System**: CMake

## Prerequisites

### Ubuntu/Debian (WSL)
```bash
sudo apt update
sudo apt install -y build-essential cmake
sudo apt install -y libmysqlclient-dev mysql-server
sudo apt install -y libargon2-dev
sudo apt install -y libcjson-dev
sudo apt install -y libssl-dev
sudo apt install -y libjwt-dev
```

### Fedora/RHEL
```bash
sudo dnf install -y gcc cmake
sudo dnf install -y mysql-devel mysql-server
sudo dnf install -y libargon2-devel
sudo dnf install -y cjson-devel
sudo dnf install -y openssl-devel
sudo dnf install -y libjwt-devel
```

## Project Structure

```
backend/
├── src/
│   ├── main.c                    # Entry point
│   ├── server.c                  # Mongoose HTTP server
│   ├── router.c                  # Route dispatcher
│   ├── controllers/              # Request handlers
│   │   ├── auth_controller.c
│   │   ├── user_controller.c
│   │   ├── dashboard_controller.c
│   │   ├── challenge_controller.c
│   │   ├── community_controller.c
│   │   └── notification_controller.c
│   ├── services/                 # Business logic
│   │   ├── auth_service.c
│   │   ├── user_service.c
│   │   ├── challenge_service.c
│   │   ├── community_service.c
│   │   └── notification_service.c
│   ├── db/                       # Database layer
│   │   ├── database.c
│   │   └── connection_pool.c
│   └── utils/                    # Utilities
│       ├── json_utils.c
│       ├── jwt_utils.c
│       ├── hash_utils.c
│       ├── string_utils.c
│       └── response_utils.c
├── include/                      # Header files
└── CMakeLists.txt               # Build configuration
```

## Database Setup

```sql
-- Create database
CREATE DATABASE word_tracker;
USE word_tracker;

-- Users table
CREATE TABLE users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(100) NOT NULL,
    email VARCHAR(255) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    bio TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    INDEX idx_email (email)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Challenges table
CREATE TABLE challenges (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    description TEXT,
    goal_type VARCHAR(50) DEFAULT 'word_count',
    goal_amount INT NOT NULL,
    start_date DATE NOT NULL,
    end_date DATE NOT NULL,
    is_public BOOLEAN DEFAULT TRUE,
    is_active BOOLEAN DEFAULT TRUE,
    creator_id INT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (creator_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_active (is_active),
    INDEX idx_dates (start_date, end_date)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- User challenges (join table)
CREATE TABLE user_challenges (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    challenge_id INT NOT NULL,
    progress INT DEFAULT 0,
    joined_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (challenge_id) REFERENCES challenges(id) ON DELETE CASCADE,
    UNIQUE KEY unique_user_challenge (user_id, challenge_id),
    INDEX idx_user (user_id),
    INDEX idx_challenge (challenge_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Community posts table
CREATE TABLE community_posts (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    title VARCHAR(255) NOT NULL,
    content TEXT,
    likes INT DEFAULT 0,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_created (created_at DESC)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Notifications table
CREATE TABLE notifications (
    id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    type VARCHAR(50) NOT NULL,
    message TEXT NOT NULL,
    is_read BOOLEAN DEFAULT FALSE,
    link VARCHAR(255),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    INDEX idx_user_unread (user_id, is_read),
    INDEX idx_created (created_at DESC)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;
```

## Configuration

Create a `.env` file in the backend directory:

```env
# Server Configuration
SERVER_PORT=8080
SERVER_HOST=0.0.0.0

# Database Configuration
DB_HOST=localhost
DB_PORT=3306
DB_NAME=word_tracker
DB_USER=root
DB_PASSWORD=your_password
DB_POOL_SIZE=10

# JWT Configuration
JWT_SECRET=your-super-secret-jwt-key-change-this-in-production
JWT_EXPIRY=86400

# CORS Configuration
CORS_ORIGIN=http://localhost:4200
```

## Build Instructions

```bash
# Navigate to backend directory
cd backend

# Create build directory
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
make

# The binary will be created as: word_tracker_server
```

## Run Instructions

```bash
# From the build directory
./word_tracker_server

# Or with custom port
PORT=8080 ./word_tracker_server
```

The server will start on `http://localhost:8080` by default.

## API Endpoints

### Authentication
- `POST /auth/login` - User login
- `POST /auth/register` - User registration

### User
- `GET /user/profile` - Get user profile (requires auth)

### Dashboard
- `GET /dashboard/stats` - Get dashboard statistics (requires auth)

### Challenges
- `GET /challenges` - List all challenges
- `POST /challenges/join` - Join a challenge (requires auth)
- `GET /challenges/:id` - Get challenge details

### Community
- `GET /community` - Get community posts

### Notifications
- `GET /notifications` - Get user notifications (requires auth)

## Testing with cURL

### Register a new user
```bash
curl -X POST http://localhost:8080/auth/register \
  -H "Content-Type: application/json" \
  -d '{"username":"testuser","email":"test@example.com","password":"password123"}'
```

### Login
```bash
curl -X POST http://localhost:8080/auth/login \
  -H "Content-Type: application/json" \
  -d '{"email":"test@example.com","password":"password123"}'
```

### Get profile (with JWT token)
```bash
curl -X GET http://localhost:8080/user/profile \
  -H "Authorization: Bearer YOUR_JWT_TOKEN"
```

### Get dashboard stats
```bash
curl -X GET http://localhost:8080/dashboard/stats \
  -H "Authorization: Bearer YOUR_JWT_TOKEN"
```

### List challenges
```bash
curl -X GET http://localhost:8080/challenges
```

### Join a challenge
```bash
curl -X POST http://localhost:8080/challenges/join \
  -H "Authorization: Bearer YOUR_JWT_TOKEN" \
  -H "Content-Type: application/json" \
  -d '{"challenge_id":1}'
```

## Response Format

All API responses follow this JSON structure:

### Success Response
```json
{
  "success": true,
  "data": { ... },
  "message": "Operation successful"
}
```

### Error Response
```json
{
  "success": false,
  "error": "Error message",
  "message": "Detailed error description"
}
```

## Security Features

- ✅ Argon2 password hashing
- ✅ JWT-based authentication
- ✅ SQL injection prevention (prepared statements)
- ✅ CORS protection
- ✅ Input validation
- ✅ Secure headers

## Performance

- Connection pooling for database
- Efficient JSON parsing with cJSON
- Non-blocking I/O with Mongoose
- Minimal memory footprint

## Development

### Adding a new endpoint

1. Add route in `src/router.c`
2. Create controller function in `src/controllers/`
3. Implement business logic in `src/services/`
4. Add database queries in `src/db/`

### Code Style

- Follow C17 standard
- Use snake_case for functions and variables
- Add error checking for all operations
- Free allocated memory properly
- Use const for read-only parameters

## Troubleshooting

### MySQL connection fails
- Check if MySQL server is running: `sudo systemctl status mysql`
- Verify credentials in `.env` file
- Ensure database exists: `mysql -u root -p -e "SHOW DATABASES;"`

### Build errors
- Ensure all dependencies are installed
- Check CMake version: `cmake --version` (should be >= 3.10)
- Clean build: `rm -rf build && mkdir build && cd build && cmake .. && make`

### Port already in use
- Change port in `.env` file
- Or kill existing process: `sudo lsof -ti:8080 | xargs kill -9`

## License

This backend is part of the Word Tracker project.

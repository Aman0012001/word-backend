# API Testing Guide

Complete guide for testing the Word Tracker C backend API using curl.

## Prerequisites

- Server running on `http://localhost:8080`
- `curl` installed
- `jq` installed (optional, for pretty JSON output): `sudo apt install jq`

## Environment Setup

```bash
# Set base URL
export API_URL="http://localhost:8080"

# For pretty output (optional)
alias curl-json='curl -s | jq'
```

## 1. Authentication Endpoints

### Register a New User

```bash
curl -X POST $API_URL/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "John Doe",
    "email": "john@example.com",
    "password": "password123"
  }' | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "message": "Account created successfully"
  },
  "message": "Registration successful"
}
```

### Login

```bash
curl -X POST $API_URL/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "john@example.com",
    "password": "password123"
  }' | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "user_id": 1,
    "username": "John Doe",
    "email": "john@example.com",
    "token": "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9..."
  },
  "message": "Login successful"
}
```

**Save the token for authenticated requests:**
```bash
export TOKEN="eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9..."
```

## 2. User Endpoints (Protected)

### Get User Profile

```bash
curl -X GET $API_URL/user/profile \
  -H "Authorization: Bearer $TOKEN" | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "id": 1,
    "username": "John Doe",
    "email": "john@example.com",
    "bio": "",
    "created_at": "2025-12-18 00:00:00",
    "initials": "JD"
  },
  "message": "Profile retrieved successfully"
}
```

## 3. Dashboard Endpoints (Protected)

### Get Dashboard Statistics

```bash
curl -X GET $API_URL/dashboard/stats \
  -H "Authorization: Bearer $TOKEN" | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "totalPlans": 10,
    "totalWords": 50000,
    "activePlans": 5,
    "completedPlans": 3
  },
  "message": "Dashboard stats retrieved successfully"
}
```

## 4. Challenge Endpoints

### List All Challenges (Public)

```bash
curl -X GET $API_URL/challenges | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": [
    {
      "id": 1,
      "name": "NaNoWriMo 2025",
      "description": "Write 50,000 words in 30 days",
      "goal_type": "word_count",
      "goal_amount": 50000,
      "participants": 42,
      "start_date": "2025-01-01",
      "end_date": "2025-01-31",
      "is_active": true
    },
    ...
  ],
  "message": "Challenges retrieved successfully"
}
```

### Get Challenge Details (Public)

```bash
curl -X GET $API_URL/challenges/1 | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "id": 1,
    "name": "NaNoWriMo 2025",
    "description": "Write 50,000 words in 30 days",
    "goal_type": "word_count",
    "goal_amount": 50000,
    "participants": 42,
    "participant_count": 42,
    "start_date": "2025-01-01",
    "end_date": "2025-01-31",
    "is_active": true,
    "is_public": true
  },
  "message": "Challenge retrieved successfully"
}
```

### Join a Challenge (Protected)

```bash
curl -X POST $API_URL/challenges/join \
  -H "Authorization: Bearer $TOKEN" \
  -H "Content-Type: application/json" \
  -d '{
    "challenge_id": 1
  }' | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": {
    "message": "Successfully joined challenge",
    "challenge_id": 1
  },
  "message": "Joined challenge successfully"
}
```

## 5. Community Endpoints

### List Community Posts (Public)

```bash
curl -X GET $API_URL/community | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": [
    {
      "id": 1,
      "author": "Demo User",
      "title": "Just hit 50k words!",
      "content": "So excited to have reached this milestone...",
      "likes": 42,
      "comments": 5,
      "created_at": "2025-12-17 10:30:00"
    },
    ...
  ],
  "message": "Community posts retrieved successfully"
}
```

## 6. Notification Endpoints (Protected)

### List Notifications

```bash
curl -X GET $API_URL/notifications \
  -H "Authorization: Bearer $TOKEN" | jq
```

**Expected Response:**
```json
{
  "success": true,
  "data": [
    {
      "id": 1,
      "type": "achievement",
      "message": "You reached 10,000 words!",
      "is_read": false,
      "link": "/dashboard",
      "created_at": "2025-12-18 09:00:00"
    },
    ...
  ],
  "message": "Notifications retrieved successfully"
}
```

## Error Responses

### 400 Bad Request

```json
{
  "success": false,
  "error": "Bad Request",
  "message": "Email and password are required"
}
```

### 401 Unauthorized

```json
{
  "success": false,
  "error": "Unauthorized",
  "message": "Invalid or expired token"
}
```

### 404 Not Found

```json
{
  "success": false,
  "error": "Not Found",
  "message": "The requested endpoint does not exist"
}
```

### 500 Internal Server Error

```json
{
  "success": false,
  "error": "Internal Server Error",
  "message": "Database connection failed"
}
```

## Complete Test Script

Save this as `test_api.sh`:

```bash
#!/bin/bash

API_URL="http://localhost:8080"

echo "🧪 Testing Word Tracker API"
echo "============================"
echo ""

# Test 1: Register
echo "1️⃣  Testing Registration..."
REGISTER_RESPONSE=$(curl -s -X POST $API_URL/auth/register \
  -H "Content-Type: application/json" \
  -d '{
    "username": "Test User",
    "email": "test@example.com",
    "password": "test123"
  }')
echo "$REGISTER_RESPONSE" | jq
echo ""

# Test 2: Login
echo "2️⃣  Testing Login..."
LOGIN_RESPONSE=$(curl -s -X POST $API_URL/auth/login \
  -H "Content-Type: application/json" \
  -d '{
    "email": "test@example.com",
    "password": "test123"
  }')
echo "$LOGIN_RESPONSE" | jq
TOKEN=$(echo "$LOGIN_RESPONSE" | jq -r '.data.token')
echo "Token: $TOKEN"
echo ""

# Test 3: Get Profile
echo "3️⃣  Testing Get Profile..."
curl -s -X GET $API_URL/user/profile \
  -H "Authorization: Bearer $TOKEN" | jq
echo ""

# Test 4: Get Dashboard Stats
echo "4️⃣  Testing Dashboard Stats..."
curl -s -X GET $API_URL/dashboard/stats \
  -H "Authorization: Bearer $TOKEN" | jq
echo ""

# Test 5: List Challenges
echo "5️⃣  Testing List Challenges..."
curl -s -X GET $API_URL/challenges | jq
echo ""

# Test 6: Join Challenge
echo "6️⃣  Testing Join Challenge..."
curl -s -X POST $API_URL/challenges/join \
  -H "Authorization: Bearer $TOKEN" \
  -H "Content-Type: application/json" \
  -d '{"challenge_id": 1}' | jq
echo ""

# Test 7: List Community
echo "7️⃣  Testing Community Posts..."
curl -s -X GET $API_URL/community | jq
echo ""

# Test 8: List Notifications
echo "8️⃣  Testing Notifications..."
curl -s -X GET $API_URL/notifications \
  -H "Authorization: Bearer $TOKEN" | jq
echo ""

echo "✅ All tests complete!"
```

Make it executable:
```bash
chmod +x test_api.sh
./test_api.sh
```

## Performance Testing

### Using Apache Bench

```bash
# Test login endpoint
ab -n 1000 -c 10 -p login.json -T application/json http://localhost:8080/auth/login

# Test challenges list
ab -n 1000 -c 10 http://localhost:8080/challenges
```

### Using wrk

```bash
# Install wrk
sudo apt install wrk

# Test challenges endpoint
wrk -t4 -c100 -d30s http://localhost:8080/challenges
```

## Debugging

### Enable verbose output

```bash
curl -v -X GET $API_URL/challenges
```

### Check server logs

The server prints logs to stdout. Look for:
- Request method and URI
- Database connection status
- Error messages

### Common Issues

1. **Connection refused**: Server not running
   ```bash
   cd build && ./word_tracker_server
   ```

2. **401 Unauthorized**: Token expired or invalid
   - Login again to get a new token

3. **500 Internal Server Error**: Database issue
   - Check MySQL is running: `sudo systemctl status mysql`
   - Verify database credentials in `.env`

4. **CORS errors**: Frontend can't connect
   - Update `CORS_ORIGIN` in `.env`
   - Restart server

## Integration with Angular Frontend

Update Angular environment file:

```typescript
// frontend/src/environments/environment.ts
export const environment = {
  production: false,
  apiUrl: 'http://localhost:8080'
};
```

The backend automatically handles CORS for the configured origin.

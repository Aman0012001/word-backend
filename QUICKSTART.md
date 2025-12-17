# Quick Start Guide - Word Tracker C Backend

Get the backend running in 5 minutes!

## Prerequisites

- Linux or WSL (Windows Subsystem for Linux)
- Ubuntu/Debian based system
- Internet connection

## Step 1: Navigate to Backend Directory

```bash
cd d:/0/word-tracker-main/backend
```

Or if you're in WSL:
```bash
cd /mnt/d/0/word-tracker-main/backend
```

## Step 2: Run the Build Script

```bash
chmod +x build.sh
./build.sh
```

This script will:
- ✅ Install all dependencies
- ✅ Download Mongoose library
- ✅ Setup MySQL database
- ✅ Create .env configuration
- ✅ Build the project

**Note**: You'll be prompted for:
1. Your sudo password (for installing packages)
2. MySQL root password (for database setup)
3. Edit .env file (to configure database credentials)

## Step 3: Run the Server

```bash
cd build
./word_tracker_server
```

You should see:
```
🚀 Word Tracker Backend Server (Pure C)
========================================

📋 Configuration:
   Server: 0.0.0.0:8080
   Database: root@localhost:3306/word_tracker
   CORS Origin: http://localhost:4200
   Pool Size: 10 connections

🔌 Initializing database connection pool...
✅ Database pool initialized (10 connections)

🌐 Initializing HTTP server...
✅ Server initialized

🎯 Server listening on http://0.0.0.0:8080
📡 Ready to accept connections...
   Press Ctrl+C to stop
```

## Step 4: Test the API

Open a new terminal and test:

```bash
# Test public endpoint
curl http://localhost:8080/challenges | jq

# Register a user
curl -X POST http://localhost:8080/auth/register \
  -H "Content-Type: application/json" \
  -d '{"username":"Test User","email":"test@example.com","password":"test123"}' | jq

# Login
curl -X POST http://localhost:8080/auth/login \
  -H "Content-Type: application/json" \
  -d '{"email":"test@example.com","password":"test123"}' | jq
```

## Step 5: Connect Angular Frontend

Update your Angular environment file:

```typescript
// frontend/src/environments/environment.ts
export const environment = {
  production: false,
  apiUrl: 'http://localhost:8080'
};
```

Then start your Angular app:

```bash
cd ../frontend
npm start
```

## That's It! 🎉

Your C backend is now running and ready to serve your Angular frontend!

## Troubleshooting

### Issue: "Permission denied" when running build.sh

**Solution**:
```bash
chmod +x build.sh
```

### Issue: MySQL connection failed

**Solution**:
```bash
# Start MySQL
sudo systemctl start mysql

# Check status
sudo systemctl status mysql

# Edit .env with correct credentials
nano .env
```

### Issue: Port 8080 already in use

**Solution**:
```bash
# Kill process on port 8080
sudo lsof -ti:8080 | xargs kill -9

# Or change port in .env
echo "SERVER_PORT=8081" >> .env
```

### Issue: Dependencies not found

**Solution**:
```bash
# Manually install dependencies
sudo apt update
sudo apt install -y build-essential cmake libmysqlclient-dev mysql-server \
    libargon2-dev libcjson-dev libssl-dev libjwt-dev
```

## Next Steps

- Read `README.md` for detailed documentation
- Check `API_TESTING.md` for API testing guide
- Review `PROJECT_SUMMARY.md` for project overview

## Support

If you encounter any issues:
1. Check the server logs (stdout)
2. Verify MySQL is running
3. Check .env configuration
4. Review error messages

## Common Commands

```bash
# Start server
cd build && ./word_tracker_server

# Stop server
Ctrl+C

# Rebuild
cd build && make

# Clean build
rm -rf build && mkdir build && cd build && cmake .. && make

# Check MySQL
sudo systemctl status mysql

# View database
mysql -u root -p word_tracker
```

Happy coding! 🚀

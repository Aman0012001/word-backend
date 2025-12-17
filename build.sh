#!/bin/bash

# Word Tracker Backend - Build and Setup Script
# This script automates the complete setup process

set -e

echo "🚀 Word Tracker Backend - Build Script"
echo "======================================="
echo ""

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if running on WSL or Linux
if ! grep -q Microsoft /proc/version 2>/dev/null && ! [ -f /etc/debian_version ]; then
    echo -e "${RED}❌ This script is designed for Linux/WSL${NC}"
    echo "Please run on Ubuntu/Debian or WSL"
    exit 1
fi

echo -e "${GREEN}✓${NC} Running on Linux/WSL"
echo ""

# Step 1: Install dependencies
echo "📦 Step 1: Installing dependencies..."
echo "This may require sudo password"
echo ""

sudo apt update
sudo apt install -y \
    build-essential \
    cmake \
    libmysqlclient-dev \
    mysql-server \
    libargon2-dev \
    libcjson-dev \
    libssl-dev \
    libjwt-dev \
    wget

echo -e "${GREEN}✓${NC} Dependencies installed"
echo ""

# Step 2: Download Mongoose
echo "🌐 Step 2: Downloading Mongoose web server library..."
cd "$(dirname "$0")"

if [ ! -f "src/mongoose.c" ]; then
    wget -q https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.c -O src/mongoose.c
    echo -e "${GREEN}✓${NC} Downloaded mongoose.c"
else
    echo -e "${YELLOW}⚠${NC}  mongoose.c already exists"
fi

if [ ! -f "include/mongoose.h" ]; then
    wget -q https://raw.githubusercontent.com/cesanta/mongoose/master/mongoose.h -O include/mongoose.h
    echo -e "${GREEN}✓${NC} Downloaded mongoose.h"
else
    echo -e "${YELLOW}⚠${NC}  mongoose.h already exists"
fi

echo ""

# Step 3: Setup database
echo "🗄️  Step 3: Setting up MySQL database..."
echo ""

# Check if MySQL is running
if ! sudo systemctl is-active --quiet mysql; then
    echo "Starting MySQL service..."
    sudo systemctl start mysql
fi

echo "Please enter your MySQL root password (or press Enter if no password):"
read -s MYSQL_ROOT_PASSWORD

if [ -z "$MYSQL_ROOT_PASSWORD" ]; then
    MYSQL_CMD="mysql -u root"
else
    MYSQL_CMD="mysql -u root -p$MYSQL_ROOT_PASSWORD"
fi

# Import database schema
if $MYSQL_CMD < database_schema.sql 2>/dev/null; then
    echo -e "${GREEN}✓${NC} Database schema imported successfully"
else
    echo -e "${RED}❌ Failed to import database schema${NC}"
    echo "Please check your MySQL credentials and try again"
    echo "You can manually import with: mysql -u root -p < database_schema.sql"
fi

echo ""

# Step 4: Configure environment
echo "⚙️  Step 4: Configuring environment..."

if [ ! -f ".env" ]; then
    cp .env.example .env
    echo -e "${GREEN}✓${NC} Created .env file from template"
    echo -e "${YELLOW}⚠${NC}  Please edit .env with your database credentials"
    echo ""
    echo "Opening .env in nano (press Ctrl+X to exit)..."
    sleep 2
    nano .env || vi .env || echo "Please edit .env manually"
else
    echo -e "${YELLOW}⚠${NC}  .env already exists"
fi

echo ""

# Step 5: Build
echo "🔨 Step 5: Building the project..."
echo ""

# Create build directory
mkdir -p build
cd build

# Run CMake
echo "Running CMake..."
if cmake .. ; then
    echo -e "${GREEN}✓${NC} CMake configuration successful"
else
    echo -e "${RED}❌ CMake configuration failed${NC}"
    exit 1
fi

echo ""

# Build
echo "Compiling..."
if make -j$(nproc); then
    echo -e "${GREEN}✓${NC} Build successful!"
else
    echo -e "${RED}❌ Build failed${NC}"
    exit 1
fi

echo ""
echo "========================================="
echo -e "${GREEN}✅ Setup complete!${NC}"
echo ""
echo "To run the server:"
echo "  cd build"
echo "  ./word_tracker_server"
echo ""
echo "The server will listen on http://localhost:8080"
echo ""
echo "Test with:"
echo "  curl http://localhost:8080/challenges"
echo ""

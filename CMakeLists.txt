cmake_minimum_required(VERSION 3.10)
project(word_tracker_backend C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O2")

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(/usr/include/mysql)

# Find required packages
find_package(Threads REQUIRED)
find_library(MYSQL_LIB mysqlclient PATHS /usr/lib /usr/lib/x86_64-linux-gnu)
find_library(ARGON2_LIB argon2)
find_library(JWT_LIB jwt)
find_library(CJSON_LIB cjson)
find_library(SSL_LIB ssl)
find_library(CRYPTO_LIB crypto)

# Source files
set(SOURCES
    src/main.c
    src/server.c
    src/router.c
    src/controllers/auth_controller.c
    src/controllers/user_controller.c
    src/controllers/dashboard_controller.c
    src/controllers/challenge_controller.c
    src/controllers/community_controller.c
    src/controllers/notification_controller.c
    src/services/auth_service.c
    src/services/user_service.c
    src/services/challenge_service.c
    src/services/community_service.c
    src/services/notification_service.c
    src/db/database.c
    src/db/connection_pool.c
    src/utils/json_utils.c
    src/utils/jwt_utils.c
    src/utils/hash_utils.c
    src/utils/string_utils.c
    src/utils/response_utils.c
)

# Create executable
add_executable(word_tracker_server ${SOURCES})

# Link libraries
target_link_libraries(word_tracker_server
    ${CMAKE_THREAD_LIBS_INIT}
    ${MYSQL_LIB}
    ${ARGON2_LIB}
    ${JWT_LIB}
    ${CJSON_LIB}
    ${SSL_LIB}
    ${CRYPTO_LIB}
    m
)

# Installation
install(TARGETS word_tracker_server DESTINATION bin)

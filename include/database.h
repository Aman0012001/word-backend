#ifndef DATABASE_H
#define DATABASE_H

#include <mysql/mysql.h>
#include <stdbool.h>

// Database connection structure
typedef struct {
  MYSQL *conn;
  bool in_use;
  int id;
} DBConnection;

// Connection pool structure
typedef struct {
  DBConnection *connections;
  int size;
  int active_count;
} DBPool;

// Global database pool
extern DBPool g_db_pool;

// Database initialization and cleanup
bool db_init(const char *host, int port, const char *user, const char *password,
             const char *database, int pool_size);
void db_cleanup(void);

// Connection pool management
DBConnection *db_get_connection(void);
void db_release_connection(DBConnection *conn);

// Query execution helpers
MYSQL_RES *db_query(DBConnection *conn, const char *query);
bool db_execute(DBConnection *conn, const char *query);
unsigned long long db_insert_id(DBConnection *conn);
unsigned long long db_affected_rows(DBConnection *conn);

// Prepared statement helpers
MYSQL_STMT *db_prepare(DBConnection *conn, const char *query);
bool db_stmt_execute(MYSQL_STMT *stmt);
void db_stmt_close(MYSQL_STMT *stmt);

// Utility functions
char *db_escape_string(DBConnection *conn, const char *str);
void db_free_result(MYSQL_RES *result);

#endif // DATABASE_H

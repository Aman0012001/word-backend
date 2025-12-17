#include "database.h"
#include "config.h"
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Global database pool
DBPool g_db_pool = {0};

// Mutex for thread-safe connection management
static pthread_mutex_t pool_mutex = PTHREAD_MUTEX_INITIALIZER;

// Initialize database connection pool
bool db_init(const char *host, int port, const char *user, const char *password,
             const char *database, int pool_size) {

  g_db_pool.size = pool_size;
  g_db_pool.active_count = 0;
  g_db_pool.connections = calloc(pool_size, sizeof(DBConnection));

  if (!g_db_pool.connections) {
    fprintf(stderr, "Failed to allocate memory for connection pool\n");
    return false;
  }

  // Initialize MySQL library
  if (mysql_library_init(0, NULL, NULL)) {
    fprintf(stderr, "Failed to initialize MySQL library\n");
    free(g_db_pool.connections);
    return false;
  }

  // Create connections
  for (int i = 0; i < pool_size; i++) {
    MYSQL *conn = mysql_init(NULL);
    if (!conn) {
      fprintf(stderr, "Failed to initialize MySQL connection %d\n", i);
      db_cleanup();
      return false;
    }

    // Set connection options
    my_bool reconnect = 1;
    mysql_options(conn, MYSQL_OPT_RECONNECT, &reconnect);
    mysql_options(conn, MYSQL_SET_CHARSET_NAME, "utf8mb4");

    // Connect to database
    if (!mysql_real_connect(conn, host, user, password, database, port, NULL,
                            0)) {
      fprintf(stderr, "Failed to connect to database (connection %d): %s\n", i,
              mysql_error(conn));
      mysql_close(conn);
      db_cleanup();
      return false;
    }

    g_db_pool.connections[i].conn = conn;
    g_db_pool.connections[i].in_use = false;
    g_db_pool.connections[i].id = i;
  }

  printf("✅ Created %d database connections\n", pool_size);
  return true;
}

// Cleanup database pool
void db_cleanup(void) {
  if (!g_db_pool.connections) {
    return;
  }

  for (int i = 0; i < g_db_pool.size; i++) {
    if (g_db_pool.connections[i].conn) {
      mysql_close(g_db_pool.connections[i].conn);
    }
  }

  free(g_db_pool.connections);
  g_db_pool.connections = NULL;
  g_db_pool.size = 0;
  g_db_pool.active_count = 0;

  mysql_library_end();
}

// Get a connection from the pool
DBConnection *db_get_connection(void) {
  pthread_mutex_lock(&pool_mutex);

  for (int i = 0; i < g_db_pool.size; i++) {
    if (!g_db_pool.connections[i].in_use) {
      g_db_pool.connections[i].in_use = true;
      g_db_pool.active_count++;
      pthread_mutex_unlock(&pool_mutex);

      // Ping to ensure connection is alive
      if (mysql_ping(g_db_pool.connections[i].conn) != 0) {
        fprintf(stderr, "Warning: Connection %d lost, attempting reconnect\n",
                i);
      }

      return &g_db_pool.connections[i];
    }
  }

  pthread_mutex_unlock(&pool_mutex);
  fprintf(stderr,
          "Warning: No available database connections (all %d in use)\n",
          g_db_pool.size);
  return NULL;
}

// Release a connection back to the pool
void db_release_connection(DBConnection *conn) {
  if (!conn)
    return;

  pthread_mutex_lock(&pool_mutex);
  conn->in_use = false;
  g_db_pool.active_count--;
  pthread_mutex_unlock(&pool_mutex);
}

// Execute a query and return result set
MYSQL_RES *db_query(DBConnection *conn, const char *query) {
  if (!conn || !conn->conn || !query) {
    return NULL;
  }

  if (mysql_query(conn->conn, query) != 0) {
    fprintf(stderr, "Query failed: %s\nError: %s\n", query,
            mysql_error(conn->conn));
    return NULL;
  }

  return mysql_store_result(conn->conn);
}

// Execute a query without returning results
bool db_execute(DBConnection *conn, const char *query) {
  if (!conn || !conn->conn || !query) {
    return false;
  }

  if (mysql_query(conn->conn, query) != 0) {
    fprintf(stderr, "Execute failed: %s\nError: %s\n", query,
            mysql_error(conn->conn));
    return false;
  }

  return true;
}

// Get last insert ID
unsigned long long db_insert_id(DBConnection *conn) {
  if (!conn || !conn->conn) {
    return 0;
  }
  return mysql_insert_id(conn->conn);
}

// Get affected rows count
unsigned long long db_affected_rows(DBConnection *conn) {
  if (!conn || !conn->conn) {
    return 0;
  }
  return mysql_affected_rows(conn->conn);
}

// Prepare a statement
MYSQL_STMT *db_prepare(DBConnection *conn, const char *query) {
  if (!conn || !conn->conn || !query) {
    return NULL;
  }

  MYSQL_STMT *stmt = mysql_stmt_init(conn->conn);
  if (!stmt) {
    fprintf(stderr, "Failed to initialize statement\n");
    return NULL;
  }

  if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0) {
    fprintf(stderr, "Failed to prepare statement: %s\nError: %s\n", query,
            mysql_stmt_error(stmt));
    mysql_stmt_close(stmt);
    return NULL;
  }

  return stmt;
}

// Execute prepared statement
bool db_stmt_execute(MYSQL_STMT *stmt) {
  if (!stmt) {
    return false;
  }

  if (mysql_stmt_execute(stmt) != 0) {
    fprintf(stderr, "Failed to execute statement: %s\n",
            mysql_stmt_error(stmt));
    return false;
  }

  return true;
}

// Close prepared statement
void db_stmt_close(MYSQL_STMT *stmt) {
  if (stmt) {
    mysql_stmt_close(stmt);
  }
}

// Escape string for safe SQL usage
char *db_escape_string(DBConnection *conn, const char *str) {
  if (!conn || !conn->conn || !str) {
    return NULL;
  }

  size_t len = strlen(str);
  char *escaped = malloc(len * 2 + 1);
  if (!escaped) {
    return NULL;
  }

  mysql_real_escape_string(conn->conn, escaped, str, len);
  return escaped;
}

// Free result set
void db_free_result(MYSQL_RES *result) {
  if (result) {
    mysql_free_result(result);
  }
}

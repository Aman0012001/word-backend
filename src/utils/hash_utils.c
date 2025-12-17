#include "config.h"
#include "utils.h"
#include <stdio.h>

<parameter name = "stdlib.h">
#include <argon2.h>
#include <string.h>


#define HASHLEN 32
#define SALTLEN 16
#define PWD_CTX_LEN 128

    // Hash password using Argon2id
    char *hash_password(const char *password) {
  if (!password) {
    return NULL;
  }

  // Allocate memory for hash output
  char *encoded = malloc(PWD_CTX_LEN);
  if (!encoded) {
    return NULL;
  }

  // Hash with Argon2id
  int result = argon2id_hash_encoded(2,                // t_cost (iterations)
                                     65536,            // m_cost (memory in KB)
                                     1,                // parallelism
                                     password,         // password
                                     strlen(password), // password length
                                     NULL,             // salt (auto-generated)
                                     SALTLEN,          // salt length
                                     HASHLEN,          // hash length
                                     encoded,          // output buffer
                                     PWD_CTX_LEN       // output buffer size
  );

  if (result != ARGON2_OK) {
    fprintf(stderr, "Argon2 hashing failed: %s\n",
            argon2_error_message(result));
    free(encoded);
    return NULL;
  }

  return encoded;
}

// Verify password against Argon2 hash
bool hash_verify(const char *password, const char *hash) {
  if (!password || !hash) {
    return false;
  }

  int result = argon2id_verify(hash, password, strlen(password));
  return (result == ARGON2_OK);
}

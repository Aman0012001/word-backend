#include "utils.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Safe string copy
char *str_copy(const char *src) {
  if (!src) {
    return NULL;
  }
  return strdup(src);
}

// String concatenation
char *str_concat(const char *str1, const char *str2) {
  if (!str1 && !str2) {
    return NULL;
  }
  if (!str1) {
    return strdup(str2);
  }
  if (!str2) {
    return strdup(str1);
  }

  size_t len1 = strlen(str1);
  size_t len2 = strlen(str2);
  char *result = malloc(len1 + len2 + 1);

  if (!result) {
    return NULL;
  }

  strcpy(result, str1);
  strcat(result, str2);

  return result;
}

// Trim whitespace from string
char *str_trim(const char *str) {
  if (!str) {
    return NULL;
  }

  // Skip leading whitespace
  while (isspace((unsigned char)*str)) {
    str++;
  }

  if (*str == '\0') {
    return strdup("");
  }

  // Find end of string
  const char *end = str + strlen(str) - 1;
  while (end > str && isspace((unsigned char)*end)) {
    end--;
  }

  // Allocate and copy trimmed string
  size_t len = end - str + 1;
  char *result = malloc(len + 1);
  if (!result) {
    return NULL;
  }

  memcpy(result, str, len);
  result[len] = '\0';

  return result;
}

// Check if string is empty or NULL
bool str_is_empty(const char *str) { return (!str || *str == '\0'); }

// URL decode
char *url_decode(const char *str) {
  if (!str) {
    return NULL;
  }

  size_t len = strlen(str);
  char *result = malloc(len + 1);
  if (!result) {
    return NULL;
  }

  size_t i = 0, j = 0;
  while (i < len) {
    if (str[i] == '%' && i + 2 < len) {
      // Decode hex character
      char hex[3] = {str[i + 1], str[i + 2], '\0'};
      result[j++] = (char)strtol(hex, NULL, 16);
      i += 3;
    } else if (str[i] == '+') {
      result[j++] = ' ';
      i++;
    } else {
      result[j++] = str[i++];
    }
  }
  result[j] = '\0';

  return result;
}

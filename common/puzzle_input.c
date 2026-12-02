#include "puzzle_input.h"

#include <curl/curl.h>
#include <curl/easy.h>

#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct memory {
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp) {
  (void)size;

  size_t realsize = nmemb;
  struct memory *mem = (struct memory *)clientp;

  char *ptr = realloc(mem->response, mem->size + realsize + 1);
  if (!ptr) {
    return CURL_WRITEFUNC_ERROR;
  }

  mem->response = ptr;
  memcpy(&(mem->response[mem->size]), data, realsize);
  mem->size += realsize;
  mem->response[mem->size] = 0;

  return realsize;
}

char *fetch_input(const int day) {
  struct memory chunk = {0};

  CURL *curl = curl_easy_init();

  if (!curl) {
    warnx("curl_easy_init failed.");
    return NULL;
  }

  const char *AOC_COOKIE = getenv("AOC_COOKIE");

  if (!AOC_COOKIE) {
    warnx("AOC_COOKIE environment variable not set.");
    curl_easy_cleanup(curl);
    free(chunk.response);
    return NULL;
  }

  char url[80];
  snprintf(url, 80, "https://adventofcode.com/2026/day/%d/input", day);

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_COOKIE, AOC_COOKIE);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

  CURLcode result;
  result = curl_easy_perform(curl);
  curl_easy_cleanup(curl);

  if (result != CURLE_OK) {
    warnx("curl_easy_perform failed.");
    free(chunk.response);
    return NULL;
  }

  if (chunk.size == 0) {
    warnx("adventofcode.com returned an empty response.");
    free(chunk.response);
    return NULL;
  }

  return chunk.response;
}

char *get_puzzle_input(const int day) {
  if (day < 1 || day > 12) {
    return NULL;
  }

  CURLcode result;
  result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result != CURLE_OK) {
    warnx("curl_global_init failed.");
    return NULL;
  }

  char *puzzle_input = fetch_input(day);

  curl_global_cleanup();

  if (!puzzle_input) {
    return NULL;
  }

  return puzzle_input;
}

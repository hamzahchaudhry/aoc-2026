#include <err.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>
#include <curl/easy.h>

struct memory {
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp);
struct memory get_input_data(void);

int main(void) {
  CURLcode result;
  result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result == CURLE_OK) {
    struct memory chunk = get_input_data();
    curl_global_cleanup();

    if (!chunk.response) {
      errx(EXIT_FAILURE, "failed to get input data from AOC site.");
    }

    free(chunk.response);
  } else {
    errx(EXIT_FAILURE, "curl_global_init failed.");
  }

  return 0;
}

struct memory get_input_data(void) {
  struct memory chunk = {0};

  CURL *curl = curl_easy_init();

  if (curl) {
    const char *AOC_COOKIE = getenv("AOC_COOKIE");

    if (!AOC_COOKIE) {
      curl_easy_cleanup(curl);
      free(chunk.response);
      chunk.response = NULL;
      chunk.size = 0;
      return chunk;
    }

    curl_easy_setopt(curl, CURLOPT_URL, "https://adventofcode.com/2026/day/1/input");
    curl_easy_setopt(curl, CURLOPT_COOKIE, AOC_COOKIE);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

    CURLcode result;
    result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
      curl_easy_cleanup(curl);
      free(chunk.response);
      chunk.response = NULL;
      chunk.size = 0;
      return chunk;
    }

    curl_easy_cleanup(curl);
    return chunk;
  }

  free(chunk.response);
  chunk.response = NULL;
  return chunk;
}

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp) {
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

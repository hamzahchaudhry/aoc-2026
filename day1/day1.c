#include <err.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>
#include <curl/easy.h>

struct memory {
  char *response;
  size_t size;
};

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp) {
  size_t realsize = nmemb;
  struct memory *mem = (struct memory *)clientp;

  char *ptr = realloc(mem->response, mem->size + realsize + 1);
  if (!ptr) {
    errx(EXIT_FAILURE, "out of memory");
  }

  mem->response = ptr;
  memcpy(&(mem->response[mem->size]), data, realsize);
  mem->size += realsize;
  mem->response[mem->size] = 0;

  return realsize;
}

int main(void) {
  CURLcode result;
  result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result == CURLE_OK) {
    // get puzzle input
    CURL *curl = curl_easy_init();

    if (curl) {
      const char *AOC_COOKIE = getenv("AOC_COOKIE");

      if (!AOC_COOKIE) {
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        errx(EXIT_FAILURE, "AOC_COOKIE environment variable not set.");
      }

      struct memory chunk = { 0 };

      curl_easy_setopt(curl, CURLOPT_URL, "https://adventofcode.com/2026/day/1/input");
      curl_easy_setopt(curl, CURLOPT_COOKIE, AOC_COOKIE);
      curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);

      CURLcode result;
      result = curl_easy_perform(curl);

      if (result != CURLE_OK) {
        free(chunk.response);
        curl_easy_cleanup(curl);
        curl_global_cleanup();
        errx(EXIT_FAILURE, "curl_easy_perform failed.");
      }

      free(chunk.response);
      curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
  } else {
    errx(EXIT_FAILURE, "curl_global_init failed.");
  }
}

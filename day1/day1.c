#include <err.h>
#include <errno.h>
#include <stdio.h>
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
int three_most_common_ids_mult(char *response);

int main(void) {
  CURLcode result;
  result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result == CURLE_OK) {
    struct memory chunk = get_input_data();
    curl_global_cleanup();

    if (!chunk.response) {
      errx(EXIT_FAILURE, "failed to get input data from AOC site.");
    }

    int answer = three_most_common_ids_mult(chunk.response);

    if (answer == -1) {
      free(chunk.response);
      errx(EXIT_FAILURE, "three_most_common_ids_mult failed.");
    }

    printf("answer: %d\n", answer);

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

int three_most_common_ids_mult(char *response) {
  int counter[1000] = {0}; // 3 digit IDs

  char *ptr = response;
  char *endptr;
  long num;

  while (*ptr != '\0') {
    errno = 0;
    num = strtol(ptr, &endptr, 10);

    if (endptr == ptr) {
      break;
    }

    if (errno == ERANGE) {
      return -1;
    }

    ptr = endptr;

    if (num < 0 || num > 999) {
      return -1;
    }

    counter[num]++;
  }

  int one = 0;
  int two = 0;
  int three = 0;

  for (int i = 0; i < 1000; ++i) {
    int curr_count = counter[i];

    if (curr_count > counter[one]) {
      three = two;
      two = one;
      one = i;
    } else if (curr_count > counter[two]) {
      three = two;
      two = i;
    } else if (curr_count > counter[three]) {
      three = i;
    }
  }

  return one * two * three;
}

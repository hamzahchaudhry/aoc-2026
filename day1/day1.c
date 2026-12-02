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
int build_counter_array(char *response, int counter[1000]);
int three_most_common_ids_mult(const int counter[1000]);
int three_least_common_ids_mult(const int counter[1000]);

int main(void) {
  CURLcode result;
  result = curl_global_init(CURL_GLOBAL_DEFAULT);

  if (result == CURLE_OK) {
    struct memory chunk = get_input_data();
    curl_global_cleanup();

    if (!chunk.response) {
      errx(EXIT_FAILURE, "failed to get input data from AOC site.");
    }

    int counter[1000] = {0}; // 3 digit IDs
    int result = build_counter_array(chunk.response, counter);
    free(chunk.response);

    if (result == -1) {
      errx(EXIT_FAILURE, "build_counter_array failed.");
    }

    printf("part 1 answer: %d\n", three_most_common_ids_mult(counter));
    printf("part 2 answer: %d\n", three_least_common_ids_mult(counter));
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

int build_counter_array(char *response, int counter[1000]) {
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

  return 0;
}

int three_most_common_ids_mult(const int counter[1000]) {
  int most_one = -1;
  int most_two = -1;
  int most_three = -1;

  for (int i = 0; i < 1000; ++i) {
    int curr_count = counter[i];

    if (curr_count == 0) {
      continue;
    }

    if (most_one == -1 || curr_count > counter[most_one]) {
      most_three = most_two;
      most_two = most_one;
      most_one = i;
    } else if (most_two == -1 || curr_count > counter[most_two]) {
      most_three = most_two;
      most_two = i;
    } else if (most_three == -1 || curr_count > counter[most_three]) {
      most_three = i;
    }
  }

  return most_one * most_two * most_three;
}

int three_least_common_ids_mult(const int counter[1000]) {
  int least_one = -1;
  int least_two = -1;
  int least_three = -1;

  for (int i = 0; i < 1000; ++i) {
    int curr_count = counter[i];

    if (curr_count == 0) {
      continue;
    }

    if (least_one == -1 || curr_count < counter[least_one]) {
      least_three = least_two;
      least_two = least_one;
      least_one = i;
    } else if (least_two == -1 || curr_count < counter[least_two]) {
      least_three = least_two;
      least_two = i;
    } else if (least_three == -1 || curr_count < counter[least_three]) {
      least_three = i;
    }
  }

  return least_one * least_two * least_three;
}

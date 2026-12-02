#include "puzzle_input.h"

#include <curl/curl.h>
#include <curl/easy.h>

#include <err.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int build_counter_array(const char *puzzle_input, int counter[static 1000]);
int three_most_common_ids_mult(const int counter[static 1000]);
int three_least_common_ids_mult(const int counter[static 1000]);

int main(void) {
  char *puzzle_input = get_puzzle_input(1);

  if (!puzzle_input) {
    return EXIT_FAILURE;
  }

  int counter[1000] = {0}; // 3 digit IDs
  int result = build_counter_array(puzzle_input, counter);

  free(puzzle_input);

  if (result == -1) {
    errx(EXIT_FAILURE, "build_counter_array failed.");
  }

  printf("part 1 answer: %d\n", three_most_common_ids_mult(counter));
  printf("part 2 answer: %d\n", three_least_common_ids_mult(counter));

  return EXIT_SUCCESS;
}

int build_counter_array(const char *puzzle_input, int counter[static 1000]) {
  const char *ptr = puzzle_input;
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

int three_most_common_ids_mult(const int counter[static 1000]) {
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

int three_least_common_ids_mult(const int counter[static 1000]) {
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

#include "puzzle_input.h"

#include <curl/curl.h>
#include <curl/easy.h>

#include <stdio.h>
#include <stdlib.h>

int robot_dist(const char *puzzle_input);

int main(void) {
  char *puzzle_input = get_puzzle_input(2);

  if (!puzzle_input) {
    return EXIT_FAILURE;
  }

  int dist = robot_dist(puzzle_input);
  printf("day 2 answer: %d", dist);

  free(puzzle_input);
  return EXIT_SUCCESS;
}

int robot_dist(const char *puzzle_input) {
  const char *p = puzzle_input;

  while (*p++) {
    printf("%c", *p);
  }

  return -1;
}

#include "puzzle_input.h"

#include <curl/curl.h>
#include <curl/easy.h>

#include <err.h>
#include <stdio.h>
#include <stdlib.h>

int colour_index(const char c);
int robot_steps_to_target(const char *instructions);

int main(void) {
  char *puzzle_input = get_puzzle_input(2);

  if (!puzzle_input) {
    return EXIT_FAILURE;
  }

  int total_distance = robot_steps_to_target(puzzle_input);
  if (total_distance == -1) {
    errx(EXIT_FAILURE, "robot_steps_to_target failed.");
  }
  printf("day 2 answer: %d\n", total_distance);

  free(puzzle_input);
  return EXIT_SUCCESS;
}

int robot_steps_to_target(const char *instructions) {
  const char *instruction = instructions;

  int total_distance = 0;
  char current_index = colour_index('r');

  while (*instruction != '\0') {
    if (*instruction == '\n') {
      break;
    }

    int target_index = colour_index(*instruction);

    if (target_index == -1) {
      return -1;
    }

    int steps_to_target = target_index - current_index;

    if (steps_to_target <= 0) {
      steps_to_target += 6;
    }

    total_distance += steps_to_target;

    current_index = target_index;
    ++instruction;
  }

  return total_distance;
}

int colour_index(const char c) {
  switch (c) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default:
    return -1;
  }
}

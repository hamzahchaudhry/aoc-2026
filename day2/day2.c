#include "puzzle_input.h"

#include <curl/curl.h>
#include <curl/easy.h>

#include <err.h>
#include <stdio.h>
#include <stdlib.h>

#define COLOUR_COUNT 6

int colour_index(const char c);
int robot_steps_to_target(const char *instructions);
int max_distance(const char *instructions);

int main(void) {
  char *puzzle_input = get_puzzle_input(2);

  if (!puzzle_input) {
    return EXIT_FAILURE;
  }

  int total_distance = robot_steps_to_target(puzzle_input);
  int max_dist = max_distance(puzzle_input);
  free(puzzle_input);

  if (total_distance == -1 || max_dist == -1) {
    errx(EXIT_FAILURE, "Invalid colour in the robot instructions.");
  }

  printf("day 2 part 1 answer: %d\n", total_distance);
  printf("day 2 part 2 answer: %d\n", max_dist);
  return EXIT_SUCCESS;
}

static int steps_between(int current_index, int target_index) {
  int steps = target_index - current_index;
  if (steps <= 0) {
    steps += COLOUR_COUNT;
  }
  return steps;
}

int robot_steps_to_target(const char *instructions) {
  const char *instruction = instructions;

  int total_distance = 0;
  int current_index = colour_index('r');

  while (*instruction != '\0') {
    if (*instruction == '\n') {
      break;
    }

    int target_index = colour_index(*instruction);

    if (target_index == -1) {
      return -1;
    }

    total_distance += steps_between(current_index, target_index);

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

int max_distance(const char *instructions) {
  size_t counts[COLOUR_COUNT] = {0};
  size_t remaining = 0;

  for (const char *instruction = instructions; *instruction != '\0' && *instruction != '\n'; ++instruction) {
    int index = colour_index(*instruction);
    if (index == -1) {
      return -1;
    }

    ++counts[index];
    ++remaining;
  }

  int current_index = colour_index('r');
  int total_distance = 0;

  while (remaining > 0) {
    int best_index = -1;
    int best_distance = 0;

    for (int index = 0; index < COLOUR_COUNT; ++index) {
      if (counts[index] == 0) {
        continue;
      }

      int distance = steps_between(current_index, index);
      if (distance > best_distance) {
        best_index = index;
        best_distance = distance;
      }
    }

    total_distance += best_distance;
    current_index = best_index;
    --counts[best_index];
    --remaining;
  }

  return total_distance;
}

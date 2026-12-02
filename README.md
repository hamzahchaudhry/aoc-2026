# Advent of Code 2026

My Advent of Code 2026 solutions in C.

- [Day 1](day1/)

## Build and run Day 1

### Dependencies

* GCC
* CMake
* libcurl

You'll also need your Advent of Code session cookie to fetch your puzzle input. Here's how to do that on Firefox-based browsers:

1. Log in at [Advent of Code](https://adventofcode.com/) and open DevTools.
2. Go to Storage, then Cookies.
3. Select `https://adventofcode.com` and copy `Value` of the cookie named `session`.
4. Export `AOC_COOKIE` as `session=<copied value>` in your local shell.

Then run these commands at repo root.

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/day1
```

For an optimized build use `-DCMAKE_BUILD_TYPE=Release` in the first command.

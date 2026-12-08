/**
 * @file main.cpp
 * @brief Command-line interface for the cube solver.
 *
 * Modes:
 *  1. Scramble: `./rcs --scramble "R U R' U' F2"`
 *     Applies the given moves to a solved cube and prints the resulting state
 *     as 54 integers (3 per line, 18 lines), in face order U, D, R, L, B, F.
 *
 *  2. Solve: `./rcs < state.txt`
 *     Reads 54 integers (0..5) from standard input and prints the number of
 *     moves followed by the moves, e.g. `3 moves: F' U' R'`.
 *
 * Example round trip:
 *   ./rcs --scramble "R U F" | ./rcs
 */
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "cube.hpp"
#include "moves.hpp"
#include "solver.hpp"

namespace {

void help() {
  std::cout << R"(Modes:
 1. Scramble: `./rcs --scramble "R U R' U' F2"`
    Applies the given moves to a solved cube and prints the resulting state
    as 54 integers (3 per line, 18 lines), in face order U, D, R, L, B, F.

 2. Solve: `./rcs < state.txt`
    Reads 54 integers (0..5) from standard input and prints the number of
    moves followed by the moves, e.g. `3 moves: F' U' R'`.

Example round trip:
  ./rcs --scramble "R U F" | ./rcs)" << '\n';

 exit(EXIT_SUCCESS);
}

/**
 * @brief Scramble mode: applies a move sequence to a solved cube and prints it.
 * @param moves Whitespace-separated moves, e.g. "R U R' U' F2".
 * @return EXIT_SUCCESS, or EXIT_FAILURE if a move in the sequence is invalid.
 */
int scramble(const std::string& moves) {
  Cube cube{};
  std::istringstream in(moves);

  // Build the solved cube. Each group of 9 stickers gets the index of its
  // face (i / 9 = 0..5 -> white, yellow, red, orange, blue, green).
  for (std::size_t i{0}; i < 54; ++i)
    cube[i] = static_cast<std::uint8_t>(i / 9);

  // Apply each whitespace-separated move in order.
  for (std::string word; in >> word;) {
    int move{parse_move(word)};

    if (move < 0) {
      std::cerr << "Invalid move: " << word << '\n';
      return EXIT_FAILURE;
    }

    cube = apply_move(cube, move);
  }

  for (std::size_t i{0}; i < 54; ++i)
    std::cout << int(cube[i]) << (i % 3 == 2 ? '\n' : ' ');

  return EXIT_SUCCESS;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc >= 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h"))
    help();

  if (argc >= 3 && std::string(argv[1]) == "--scramble")
    return scramble(argv[2]);

  // Read the cube state from standard input.
  Cube cube{};
  for (std::size_t i{0}; i < 54; ++i) {
    int val{0};
    if (!(std::cin >> val) || val < 0 || val > 5) {
      std::cerr << "Invalid input: 54 integers between 0 and 5 were expected.\n";
      return EXIT_FAILURE;
    }
    cube[i] = static_cast<std::uint8_t>(val);
  }

  std::vector<int> solution;
  if (!solve(cube, solution)) {
    std::cerr << "No solution found within the memory limit.\n";
    return EXIT_FAILURE;
  }

  std::cout << solution.size() << " moves:";
  for (int m : solution) std::cout << ' ' << move_name(m);
  std::cout << '\n';
  return EXIT_SUCCESS;
}
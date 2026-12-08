/**
 * @file moves.hpp
 * @brief Move tables and move utilities (apply, parse, print, invert).
 */
#pragma once

#include <array>
#include <string>

#include "cube.hpp"

/**
 * @brief Returns the 18 move permutations, built on first use.
 *
 * For each face, the quarter-turn is computed geometrically (see moves.cpp);
 * the half-turn and the counter-clockwise turn are obtained by composition.
 * Move `face * 3 + 0/1/2` corresponds to X, X2, X'.
 *
 * @return Reference to the table of permutations, in gather form.
 */
const std::array<Permutation, MOVE_COUNT>& move_table();

/**
 * @brief Applies a move to a cube.
 * @param cube The cube state before the move.
 * @param move Move index (0..17).
 * @return A new cube with the move applied. The input is not modified.
 */
Cube apply_move(const Cube& cube, int move);

/**
 * @brief Converts a move notation (e.g. "U", "R2", "F'") into a move index.
 * @param word String representing the move to parse.
 * @return The move index (0 to 17), or -1 if the face letter is invalid.
 */
int parse_move(const std::string& word);

/**
 * @brief Inverse of parse_move: converts a move index to notation.
 * @param move Move index (0..17).
 * @return The notation of the move (e.g. "U", "R2", "F'").
 */
std::string move_name(int move);

/**
 * @brief Returns the move that undoes the given move.
 *
 * Same face, mirrored rotation type: X <-> X', and X2 is its own inverse.
 *
 * @param move Move index (0..17).
 * @return The index of the inverse move.
 */
int inverse_move(int move);
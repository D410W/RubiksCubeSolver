/**
 * @file solver.hpp
 * @brief Bidirectional breadth-first search solver.
 *
 * Plain BFS only solves short scrambles (roughly 10-11 moves with the default
 * memory limit). The input state is not checked for physical validity.
 */
#pragma once

#include <cstddef>
#include <vector>

#include "cube.hpp"

/// Soft limit on the total number of states stored by both searches.
/// It is only checked between BFS levels, so actual peak memory can exceed it.
constexpr std::size_t MAX_STATES = 15'000'000;

/**
 * @brief Solves a cube with bidirectional BFS.
 *
 * One search starts from the scrambled cube, the other from the solved cube.
 * At each step the search with the smaller frontier is expanded by one full
 * level. When the searches meet, the solution is the path from the start to the
 * meeting state followed by the path from the meeting state to the solved cube.
 *
 * @param initial The cube to solve.
 * @param[out] solution Sequence of move indices that solves the cube. Empty if
 *             the cube is already solved.
 * @return true on success; false if the state limit (MAX_STATES) was reached,
 *         or the search space was exhausted, before the searches met.
 */
bool solve(const Cube& initial, std::vector<int>& solution);
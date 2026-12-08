/**
 * @file cube.hpp
 * @brief Core cube types and constants.
 *
 * A cube is an array of 54 stickers (6 faces x 9 stickers). Each entry holds
 * the colour (0..5) of that sticker. Sticker `i` belongs to face `i / 9` and
 * sits at position `i % 9` on that face (row-major, 3x3). The solved state is
 * therefore `cube[i] == i / 9`.
 *
 * Face order (and colour index in the solved state):
 *   0 = U, 1 = D, 2 = R, 3 = L, 4 = B, 5 = F.
 *
 * There are 18 moves: 6 faces x {90 deg clockwise, 180 deg, 90 deg
 * counter-clockwise}. A move index is `face * 3 + type`, where type is
 * 0 (X), 1 (X2) or 2 (X').
 */
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

/// A cube state: the colour (0..5) of each of the 54 stickers.
using Cube = std::array<std::uint8_t, 54>;

/**
 * A permutation of the 54 sticker positions, stored in "gather" form:
 * applying permutation `p` to cube `c` yields `new[i] = c[p[i]]`.
 */
using Permutation = std::array<std::uint8_t, 54>;

/// Faces of the cube, in the same order used by the sticker array.
enum Face { UP, DOWN, RIGHT, LEFT, BACK, FRONT };

constexpr int MOVE_COUNT = 18;                  ///< 6 faces * {90, 180, 270}
constexpr const char* FACE_NAMES = "UDRLBF";    ///< Letter of each face, by Face index.
constexpr std::uint8_t NO_MOVE = 255;           ///< Sentinel: "no move" (search roots).

/**
 * @brief Hash functor for Cube, so it can be used as an unordered_map key.
 *
 * Uses the 64-bit FNV-1a hash over the 54 sticker bytes.
 */
struct CubeHash {
  std::size_t operator()(const Cube& c) const noexcept {
    std::uint64_t h{1469598103934665603ULL};  // FNV-1a offset basis
    for (auto b : c) {
      h ^= b;
      h *= 1099511628211ULL;  // FNV-1a prime
    }
    return static_cast<std::size_t>(h);
  }
};
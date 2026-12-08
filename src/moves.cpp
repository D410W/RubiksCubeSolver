#include "moves.hpp"

#include <cstddef>
#include <numeric>

#include "geometry.hpp"

namespace {

/**
 * @brief Builds the 18 move permutations geometrically.
 *
 * For each face:
 *  1. Take every sticker lying on the layer being turned (those whose position
 *     has `dot(pos, normal) == 1`).
 *  2. Rotate its position and its normal by 90 degrees clockwise (see
 *     `rotate_cw`) to find where the sticker lands and which face it ends up
 * on.
 *  3. Record that mapping as the quarter-turn permutation `q1`.
 *  4. Compose `q1` with itself to get the half-turn (`q2`) and the
 *     counter-clockwise quarter-turn (`q3 = q1^3`).
 */
std::array<Permutation, MOVE_COUNT> build_moves() {
  // lookup[cubie position][face] -> index of the sticker at that spot.
  int lookup[27][6] = {};
  Vec3 pos[54];  // 3D position of every sticker
  for (int f = 0; f < 6; ++f)
    for (int s = 0; s < 9; ++s) {
      pos[f * 9 + s] = sticker_position(f, s);
      lookup[encode_position(pos[f * 9 + s])][f] = f * 9 + s;
    }

  std::array<Permutation, MOVE_COUNT> moves{};
  for (int f = 0; f < 6; ++f) {
    Vec3 n = NORMALS[f];
    Permutation q1;
    std::iota(q1.begin(), q1.end(), 0);  // start from the identity

    for (int i = 0; i < 54; ++i) {
      if (dot(pos[i], n) != 1) continue;  // sticker is outside the turned layer
      Vec3 p2 = rotate_cw(pos[i], n);     // where its cubie goes
      int f2 =
          face_of_normal(rotate_cw(NORMALS[i / 9], n));  // face it lands on
      // Gather form: the sticker that ends at the destination came from `i`.
      q1[lookup[encode_position(p2)][f2]] = static_cast<std::uint8_t>(i);
    }

    // Powers of q1 by composition.
    Permutation q2, q3;
    for (int i = 0; i < 54; ++i) q2[i] = q1[q1[i]];
    for (int i = 0; i < 54; ++i) q3[i] = q1[q2[i]];

    moves[f * 3 + 0] = q1;  // X  (90 deg clockwise)
    moves[f * 3 + 1] = q2;  // X2 (180 deg)
    moves[f * 3 + 2] = q3;  // X' (90 deg counter-clockwise)
  }
  return moves;
}

}  // namespace

const std::array<Permutation, MOVE_COUNT>& move_table() {
  static const std::array<Permutation, MOVE_COUNT> table = build_moves();
  return table;
}

Cube apply_move(const Cube& cube, int move) {
  const Permutation& p{move_table()[static_cast<std::size_t>(move)]};
  Cube new_cube{};
  for (std::size_t i{0}; i < 54; ++i) new_cube[i] = cube[p[i]];
  return new_cube;
}

int parse_move(const std::string& word) {
  int face{static_cast<int>(std::string(FACE_NAMES).find(word[0]))};
  if (face < 0) return -1;

  int type{0};

  /*
   * Rotation type:
   * - 0: clockwise quarter turn
   * - 1: half turn
   * - 2: counter-clockwise quarter turn
   */
  if (word.size() > 1) type = (word[1] == '2') ? 1 : (word[1] == '\'') ? 2 : 0;

  // Each move maps to one index: face * 3 + type.
  return face * 3 + type;
}

std::string move_name(int move) {
  std::string s(1, FACE_NAMES[move / 3]);

  int t{move % 3};
  if (t == 1) s += '2';
  if (t == 2) s += '\'';

  return s;
}

int inverse_move(int move) { return (move / 3) * 3 + (2 - move % 3); }
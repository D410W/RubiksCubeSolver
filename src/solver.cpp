#include "solver.hpp"

#include <algorithm>
#include <unordered_map>

#include "moves.hpp"

namespace {

/**
 * Visited-state table for one search direction.
 * Maps state -> the move that was applied to reach it from its parent
 * (`NO_MOVE` for the root of the search).
 */
using Visited = std::unordered_map<Cube, std::uint8_t, CubeHash>;

/**
 * @brief Expands one full BFS level of one search direction.
 *
 * For every state in `frontier`, generates all successors (skipping moves on
 * the same face as the move that produced the state, since those would be
 * redundant, e.g. `R` followed by `R2`). New states are recorded in `mine` and
 * collected into the next frontier. If a new state is already known to the
 * opposite search (`other`), the two searches have met.
 *
 * @param[in,out] frontier States of the current level; replaced by the next
 *                level on return (unless a meeting was found).
 * @param[in,out] mine Visited table of the search being expanded.
 * @param other Visited table of the opposite search (read-only).
 * @param[out] meet Set to the meeting state when one is found.
 * @return true if the two searches met during this expansion.
 */
bool expand(std::vector<Cube>& frontier, Visited& mine, const Visited& other,
            Cube& meet) {
  std::vector<Cube> next;
  for (const Cube& s : frontier) {
    std::uint8_t last = mine.at(s);  // move that produced `s`
    for (int m = 0; m < MOVE_COUNT; ++m) {
      // Prune: never turn the same face twice in a row.
      if (last != NO_MOVE && m / 3 == last / 3) continue;
      Cube c = apply_move(s, m);
      if (mine.count(c)) continue;  // already reached by this search
      mine.emplace(c, static_cast<std::uint8_t>(m));
      if (other.count(c)) {  // the two searches meet here
        meet = c;
        return true;
      }
      next.push_back(c);
    }
  }
  frontier = std::move(next);
  return false;
}

}  // namespace

bool solve(const Cube& initial, std::vector<int>& solution) {
  // Solved state: each group of 9 stickers gets the index of its face.
  Cube goal{};
  for (std::size_t i{0}; i < 54; ++i)
    goal[i] = static_cast<std::uint8_t>(i / 9);

  solution.clear();
  if (initial == goal) return true;  // Already solved: 0 moves.

  // fwd: states reached from the initial cube.
  // bwd: states reached from the solved cube.
  // Each map stores state -> move used to reach it (NO_MOVE at the root).
  Visited fwd, bwd;
  fwd.emplace(initial, NO_MOVE);
  bwd.emplace(goal, NO_MOVE);

  // Frontiers: states of the most recent level of each search, not yet
  // expanded.
  std::vector<Cube> ff{initial}, bf{goal};
  Cube meet{};        // state where the two searches meet
  bool found{false};  // true once the meeting happens

  // Repeat while there are states to expand and the memory limit is respected.
  while (!ff.empty() && !bf.empty() && fwd.size() + bwd.size() < MAX_STATES) {
    // Expand one whole level of the SMALLER frontier: this keeps both searches
    // balanced and avoids growing the side that explodes faster.
    found = (ff.size() <= bf.size()) ? expand(ff, fwd, bwd, meet)
                                     : expand(bf, bwd, fwd, meet);
    if (found) break;
  }

  if (!found)
    return false;  // ran out of memory budget (or states) without meeting

  // Part 1: from the initial cube to `meet`.
  // Walk backwards from `meet`, undoing the move that led to each state; the
  // moves come out in reverse order, hence the reverse at the end.
  std::vector<int> head;
  for (Cube cur{meet}; fwd.at(cur) != NO_MOVE;) {
    int m{fwd.at(cur)};  // move that generated `cur`
    head.push_back(m);
    cur = apply_move(cur, inverse_move(m));  // step back to the parent state
  }
  std::reverse(head.begin(), head.end());

  // Part 2: from `meet` to the solved cube.
  // Here `meet` was generated from the solved cube, so to travel towards it we
  // apply the INVERSE of each stored move. The order is already correct.
  std::vector<int> tail;
  for (Cube cur{meet}; bwd.at(cur) != NO_MOVE;) {
    int m{bwd.at(cur)};
    tail.push_back(inverse_move(m));
    cur = apply_move(cur, inverse_move(m));
  }

  // Final solution = path to the meeting point + path from there to solved.
  solution = head;
  solution.insert(solution.end(), tail.begin(), tail.end());
  return true;
}
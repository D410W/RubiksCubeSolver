/**
 * @file geometry.hpp
 * @brief Small 3D integer geometry helpers used to generate the move tables.
 *
 * The cube is centred at the origin; cubies sit at coordinates in {-1, 0, 1}.
 */
#pragma once

#include "cube.hpp"

/// A 3D integer vector. Used for sticker positions and face normals.
struct Vec3 {
  int x, y, z;
};

/// Outward normal of each face, indexed by Face.
inline constexpr Vec3 NORMALS[6]{
    {0, 1, 0},   // U
    {0, -1, 0},  // D
    {1, 0, 0},   // R
    {-1, 0, 0},  // L
    {0, 0, -1},  // B
    {0, 0, 1},   // F
};

/// @brief Dot product of two vectors.
inline constexpr int dot(Vec3 u, Vec3 v) {
  return u.x * v.x + u.y * v.y + u.z * v.z;
}

/// @brief Cross product u x v.
inline constexpr Vec3 cross(Vec3 u, Vec3 v) {
  return {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
}

/**
 * @brief Rotates vector `u` by 90 degrees clockwise, as seen from outside the
 * face whose outward normal (rotation axis) is `v`.
 *
 * Uses Rodrigues' rotation formula specialised to 90 degrees:
 * `u' = v * (v . u) - (v x u)`
 *
 * - `v * (v . u)`: the component of `u` parallel to the axis, which does not
 *   change under the rotation.
 * - `(v x u)`: the perpendicular component, rotated; the minus sign selects the
 *   clockwise direction.
 *
 * @param u Vector to rotate.
 * @param v Rotation axis (a unit face normal).
 * @return The rotated vector.
 */
inline constexpr Vec3 rotate_cw(Vec3 u, Vec3 v) {
  int d{dot(v, u)};
  Vec3 c{cross(v, u)};
  return {v.x * d - c.x, v.y * d - c.y, v.z * d - c.z};
}

/**
 * @brief Finds the face whose outward normal equals `n`.
 * @param n A unit axis-aligned vector.
 * @return The Face index (0..5), or -1 if `n` is not a face normal.
 */
inline constexpr int face_of_normal(Vec3 n) {
  for (int f{0}; f < 6; ++f)
    if (NORMALS[f].x == n.x && NORMALS[f].y == n.y && NORMALS[f].z == n.z)
      return f;
  return -1;
}

/**
 * @brief 3D position of sticker `s` on face `f`.
 *
 * The position is that of the cubie carrying the sticker, with coordinates in
 * {-1, 0, 1}. Within a face, `s` is row-major (`r = s / 3`, `c = s % 3`), and
 * the formulas below define how rows/columns map onto the axes for each face
 * (i.e. the unfolded-net layout of the cube).
 *
 * @param f Face index (0..5).
 * @param s Sticker index within the face (0..8).
 */
inline constexpr Vec3 sticker_position(int f, int s) {
  int r = s / 3, c = s % 3;
  switch (f) {
    case UP:
      return {c - 1, 1, r - 1};
    case DOWN:
      return {c - 1, -1, 1 - r};
    case RIGHT:
      return {1, 1 - r, 1 - c};
    case LEFT:
      return {-1, 1 - r, c - 1};
    case BACK:
      return {1 - c, 1 - r, -1};
    default:
      return {c - 1, 1 - r, 1};  // FRONT
  }
}

/**
 * @brief Encodes a cubie position into a unique index 0..26.
 * @param p Position with coordinates in {-1, 0, 1}.
 */
inline constexpr int encode_position(Vec3 p) {
  return (p.x + 1) * 9 + (p.y + 1) * 3 + (p.z + 1);
}
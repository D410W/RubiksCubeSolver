#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using Cube = std::array<std::uint8_t, 54>;
using Permutation = std::array<std::uint8_t, 54>;

struct CubeHash {
  std::size_t operator()(const Cube& c) const noexcept {
    std::uint64_t h{1469598103934665603ULL};  // FNV-1a
    for (auto b : c) {
      h ^= b;
      h *= 1099511628211ULL;
    }
    return static_cast<std::size_t>(h);
  }
};

enum Face { UP, DOWN, RIGHT, LEFT, BOTTOM, FRONT };

constexpr int NOMBRE_DE_MOUVEMENTS = 18;  // 6 faces * {90, 180, 270}
constexpr const char* NOMS_DES_FACES = "UDRLBF";
constexpr std::uint8_t SANS_MOUVE = 255;
constexpr std::size_t ETATS_MAXIMUM = 15'000'000;

struct Vecteur {
  int x, y, z;
};

constexpr Vecteur NORMALES[6]{
    {0, 1, 0},   // U
    {0, -1, 0},  // D
    {1, 0, 0},   // R
    {-1, 0, 0},  // L
    {0, 0, -1},  // B
    {0, 0, 1},   // F
};

int dot(Vecteur u, Vecteur v) { return u.x * v.x + u.y * v.y + u.z * v.z; }

Vecteur cross(Vecteur u, Vecteur v) {
  return {u.y * v.z - u.z * v.y, u.z * v.x - u.x * v.z, u.x * v.y - u.y * v.x};
}

/*
 * Gira o vetor u em 90 graus, no sentido horario visto de fora da face
 * cuja normal (eixo de rotacao) e v.
 *
 * Formula de Rodrigues para 90 graus: u' = v * (v . u) - (v x u)
 *
 * - v * (v . u): parte de u paralela ao eixo, que nao muda na rotacao.
 * - (v x u): parte perpendicular, girada; o sinal negativo escolhe o sentido
 * horario.
 */
Vecteur rot(Vecteur u, Vecteur v) {
  int d{dot(v, u)};
  Vecteur c{cross(v, u)};
  return {v.x * d - c.x, v.y * d - c.y, v.z * d - c.z};
}

int face_of_normal(Vecteur n) {
  for (int f{0}; f < 6; ++f)
    if (NORMALES[f].x == n.x && NORMALES[f].y == n.y && NORMALES[f].z == n.z)
      return f;
  return -1;
}

Vecteur sticker_pos(int f, int s) {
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
    case BOTTOM:
      return {1 - c, 1 - r, -1};
    default:
      return {c - 1, 1 - r, 1};  // F
  }
}

int enc(Vecteur p) { return (p.x + 1) * 9 + (p.y + 1) * 3 + (p.z + 1); }

std::array<Permutation, NOMBRE_DE_MOUVEMENTS> build_moves() {
  int lookup[27][6];
  Vecteur pos[54];
  for (int f = 0; f < 6; ++f)
    for (int s = 0; s < 9; ++s) {
      pos[f * 9 + s] = sticker_pos(f, s);
      lookup[enc(pos[f * 9 + s])][f] = f * 9 + s;
    }

  std::array<Permutation, NOMBRE_DE_MOUVEMENTS> moves{};
  for (int f = 0; f < 6; ++f) {
    Vecteur n = NORMALES[f];
    Permutation q1;
    std::iota(q1.begin(), q1.end(), 0);

    for (int i = 0; i < 54; ++i) {
      if (dot(pos[i], n) != 1) continue;  // fora da camada girada
      Vecteur p2 = rot(pos[i], n);
      int f2 = face_of_normal(rot(NORMALES[i / 9], n));
      q1[lookup[enc(p2)][f2]] = static_cast<std::uint8_t>(i);
    }

    Permutation q2, q3;
    for (int i = 0; i < 54; ++i) q2[i] = q1[q1[i]];
    for (int i = 0; i < 54; ++i) q3[i] = q1[q2[i]];

    moves[f * 3 + 0] = q1;
    moves[f * 3 + 1] = q2;
    moves[f * 3 + 2] = q3;
  }
  return moves;
}

const std::array<Permutation, NOMBRE_DE_MOUVEMENTS> MOUVEMENTS = build_moves();

// =============================================================================

/**
 * @brief ...
 * @param cube ...
 * @param mouvement ...
 * @return ...
 */
Cube appliquer_mouvement(const Cube& cube, int mouvement) {
  const Permutation& p{MOUVEMENTS[static_cast<size_t>(mouvement)]};
  Cube nouveau_cube{};
  for (size_t i{0}; i < 54; ++i) nouveau_cube[i] = cube[p[i]];
  return nouveau_cube;
}

/**
 * @brief Convertit une notation de mouvement (ex. "U", "R2", "F'") en un index
 * de coup.
 * @param mot Chaîne représentant le mouvement à analyser.
 * @return L'index du coup (de 0 à 17), ou -1 si la face est invalide.
 */
int analyser_mouvement(const std::string& mot) {
  int face{static_cast<int>(std::string(NOMS_DES_FACES).find(mot[0]))};
  if (face < 0) return -1;

  int type{0};

  /*
   * Type de rotation (t) :
   * - 0 : quart de tour dans le sens horaire
   * - 1 : demi-tour
   * - 2 : quart de tour dans le sens antihoraire
   */
  if (mot.size() > 1) type = (mot[1] == '2') ? 1 : (mot[1] == '\'') ? 2 : 0;

  //!< Nous mappons chaque mouvement sur un index de coup.
  return face * 3 + type;
}

/**
 * @brief Effectue l'opération inverse de analyser_mouvement.
 * @param mouvement Index du coup à convertir.
 * @return La notation correspondante du mouvement (ex. "U", "R2", "F'").
 */
std::string nom_mouvement(int mouvement) {
  std::string s(1, NOMS_DES_FACES[mouvement / 3]);

  int t{mouvement % 3};
  if (t == 1) s += '2';
  if (t == 2) s += '\'';

  return s;
}

/**
 * @brief ...
 * @param mouvement ...
 * @return Le mouvement inverse au mouvement reçu.
 */
int inverse(int mouvement) { return (mouvement / 3) * 3 + (2 - mouvement % 3); }

// =============================================================================

using Visited = std::unordered_map<Cube, std::uint8_t, CubeHash>;

bool expand(std::vector<Cube>& frontier, Visited& mine, const Visited& other,
            Cube& meet) {
  std::vector<Cube> next;
  for (const Cube& s : frontier) {
    std::uint8_t last = mine.at(s);
    for (int m = 0; m < NOMBRE_DE_MOUVEMENTS; ++m) {
      if (last != SANS_MOUVE && m / 3 == last / 3) continue;
      Cube c = appliquer_mouvement(s, m);
      if (mine.count(c)) continue;
      mine.emplace(c, static_cast<std::uint8_t>(m));
      if (other.count(c)) {
        meet = c;
        return true;
      }
      next.push_back(c);
    }
  }
  frontier = std::move(next);
  return false;
}

bool resoudre(const Cube& initial, std::vector<int>& solution) {
  // Estado resolvido: cada grupo de 9 facetas recebe o indice da sua face.
  Cube objectif{};
  for (std::size_t i{0}; i < 54; ++i)
    objectif[i] = static_cast<std::uint8_t>(i / 9);

  solution.clear();
  if (initial == objectif) return true;  // Já esta resolvido: 0 jogadas.

  // fwd: estados alcancados a partir do cubo inicial.
  // bwd: estados alcancados a partir do cubo resolvido.
  // Cada mapa guarda estado -> jogada usada para chegar nele (SANS_MOUVE na
  // raiz).
  Visited fwd, bwd;
  fwd.emplace(initial, SANS_MOUVE);
  bwd.emplace(objectif, SANS_MOUVE);

  // Fronteiras: estados do nivel mais recente de cada busca, ainda nao expandidos.
  std::vector<Cube> ff{initial}, bf{objectif};
  Cube meet{};        // estado onde as duas buscas se encontram
  bool trouv{false};  // true quando o encontro acontece

  // Repete enquanto houver estados a expandir e a memoria estiver dentro do
  // limite.
  while (!ff.empty() && !bf.empty() && fwd.size() + bwd.size() < ETATS_MAXIMUM) {
    // Expande um nivel inteiro da fronteira MENOR: mantem as duas buscas
    // equilibradas e evita crescer o lado que explode mais rapido.
    trouv = (ff.size() <= bf.size()) ? expand(ff, fwd, bwd, meet)
                                     : expand(bf, bwd, fwd, meet);
    if (trouv) break;
  }

  if (!trouv) return false;  // acabou a memoria (ou os estados) sem encontro

  // Parte 1: do cubo inicial ate `meet`.
  // Anda de `meet` para tras, desfazendo a jogada que levou a cada estado;
  // as jogadas saem em ordem inversa, por isso o reverse no fim.
  std::vector<int> head;
  for (Cube cur{meet}; fwd.at(cur) != SANS_MOUVE;) {
    int m{fwd.at(cur)};  // jogada que gerou `cur`
    head.push_back(m);
    cur = appliquer_mouvement(cur, inverse(m));  // volta ao estado pai
  }
  std::reverse(head.begin(), head.end());

  // Parte 2: de `meet` ate o cubo resolvido.
  // Aqui `meet` foi gerado a partir do resolvido, entao para ir ate ele
  // aplicamos a INVERSA de cada jogada guardada. A ordem ja esta certa.
  std::vector<int> tail;
  for (Cube cur{meet}; bwd.at(cur) != SANS_MOUVE;) {
    int m{bwd.at(cur)};
    tail.push_back(inverse(m));
    cur = appliquer_mouvement(cur, inverse(m));
  }

  // Solucao final = caminho ate o encontro + caminho do encontro ao resolvido.
  solution = head;
  solution.insert(solution.end(), tail.begin(), tail.end());
  return true;
}

int melanger(int _, char** argv) {
  Cube cube{};
  std::istringstream in(argv[2]);

  /*
   * Assemble le cube résolu. Chaque groupe de 9 facettes reçoit l'indice de sa
   * face (i / 9 = 0..5 -> blanc, jaune, rouge, orange, bleu, vert).
   */
  for (std::size_t i{0}; i < 54; ++i)
    cube[i] = static_cast<std::uint8_t>(i / 9);

  for (std::string mot; in >> mot;) {
    int mouvement{analyser_mouvement(mot)};

    if (mouvement < 0) {
      std::cerr << "Mouvement invalide: " << mot << '\n';
      return EXIT_FAILURE;
    }

    cube = appliquer_mouvement(cube, mouvement);
  }

  for (std::size_t i{0}; i < 54; ++i)
    std::cout << int(cube[i]) << (i % 3 == 2 ? '\n' : ' ');

  return EXIT_SUCCESS;
}

int main(int argc, char** argv) {
  if (argc >= 3 && std::string(argv[1]) == "--scramble")
    return melanger(argc, argv);

  Cube cube{};
  for (size_t i{0}; i < 54; ++i) {
    int val{0};
    if (!(std::cin >> val) || val < 0 || val > 5) {
      std::cerr << "Entrée invalide : 54 entiers compris entre 0 et 5 étaient "
                   "attendus.\n";
      return EXIT_FAILURE;
    }
    cube[i] = static_cast<std::uint8_t>(val);
  }

  std::vector<int> solution;
  if (!resoudre(cube, solution)) {
    std::cerr << "Aucune solution dans la limite de mémoire.\n";
    return EXIT_FAILURE;
  }

  std::cout << solution.size() << " jogadas:";
  for (int m : solution) std::cout << ' ' << nom_mouvement(m);
  std::cout << '\n';
  return EXIT_SUCCESS;
}
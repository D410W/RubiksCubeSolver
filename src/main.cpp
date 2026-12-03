#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>

using Cube = std::array<std::uint8_t, 54>;

int main(int argc, char **argv)
{
  Cube cube{};
  for (int i = 0; i < 54; ++i)
  {
    int val{0};
    if (!(std::cin >> val))
    {
      std::cout << "Bonjour de « rcs » !\n";
      return EXIT_SUCCESS;
    }
    cube[i] = static_cast<std::uint8_t>(val);
  }
  return EXIT_SUCCESS;
}
#include <iostream>

#include "core/cpu.hpp"

int main() {
  Cpu cpu;
  std::cout << cpu.getFlag(Flag::C) << '\n';
}
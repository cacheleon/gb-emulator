#include <iostream>

#include "core/cpu/cpu.hpp"

int main() {
  Cpu cpu;
  std::cout << cpu.getFlag(Flag::C) << '\n';
}
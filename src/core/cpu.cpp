#include <cpu.hpp>

#include <cstdint>

bool Cpu::getFlag(Flag flag) const {
  return (this->f_ & static_cast<std::uint8_t>(flag)) != 0;
}
#pragma once

#include <array>
#include <cstdint>
#include <stdexcept>

#include "core/cpu/cpu.hpp"

// An opcode handler executes one instruction and returns the cycles it took.
using OpFn = std::uint8_t (*)(Cpu&);

namespace op {

[[noreturn]] inline std::uint8_t todo(Cpu& /*cpu*/) {
  throw std::runtime_error("Unimplemented opcode");
}

// clang-format off
inline constexpr std::array<OpFn, 256> kTable = {
  //       x0    x1    x2    x3    x4    x5    x6    x7    x8    x9    xA    xB    xC    xD    xE    xF
  /* 0x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 1x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 2x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 3x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 4x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 5x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 6x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 7x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 8x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* 9x */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Ax */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Bx */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Cx */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Dx */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Ex */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
  /* Fx */ todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo, todo,
};
// clang-format on

}  // namespace op

inline std::uint8_t execute(Cpu& cpu) {
  std::uint8_t const opcode = cpu.fetch8();
  return op::kTable[opcode](cpu);
}

#pragma once
#include <cstdint>

#include "core/bytes.hpp"

enum class Reg8 {
  A,
  B,
  C,
  D,
  E,
  F,
  H,
  L,
};

enum class Reg16 {
  AF,
  BC,
  DE,
  HL,
  SP,
};

enum class Flag : std::uint8_t {
  Z = 0x80,
  N = 0x40,
  H = 0x20,
  C = 0x10,
};

class Cpu {
 public:
  Cpu() = default;

  [[nodiscard]] bool getFlag(Flag flag) const;
  void setFlag(Flag flag, bool value);

  [[nodiscard]] std::uint8_t getReg8(Reg8 reg) const;
  void setReg8(Reg8 reg, std::uint8_t value);

  [[nodiscard]] std::uint16_t getReg16(Reg16 reg) const;
  void setReg16(Reg16 reg, std::uint16_t value);

  [[nodiscard]] std::uint8_t fetch8() {
    uint8_t const val = readRam(this->pc_);
    this->pc_ += 1;
    return val;
  }

  [[nodiscard]] std::uint16_t fetch16() {
    uint8_t const low = fetch8();
    uint8_t const high = fetch8();
    uint16_t const val = bytes::mergeBytes(high, low);
    return val;
  }

  [[nodiscard]] uint8_t readRam(uint16_t addr) { return 0; }  // TODO!!
  void writeRam(uint16_t addr, uint8_t val) {}                // TODO!!

 private:
  std::uint8_t a_ = 0x00;
  std::uint8_t b_ = 0x00;
  std::uint8_t c_ = 0x00;
  std::uint8_t d_ = 0x00;
  std::uint8_t e_ = 0x00;
  std::uint8_t f_ = 0x00;
  std::uint8_t h_ = 0x00;
  std::uint8_t l_ = 0x00;
  std::uint16_t sp_ = 0x0000;
  std::uint16_t pc_ = 0x0000;
};

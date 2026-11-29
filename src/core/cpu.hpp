#pragma once
#include <cstdint>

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
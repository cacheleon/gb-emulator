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
  Cpu() {
    this->a_ = 0x00;
    this->b_ = 0x00;
    this->c_ = 0x00;
    this->d_ = 0x00;
    this->e_ = 0x00;
    this->f_ = 0x00;
    this->h_ = 0x00;
    this->l_ = 0x00;
    this->sp_ = 0x0000;
    this->pc_ = 0x0000;
  }

  [[nodiscard]] bool getFlag(Flag flag) const;

private:
  std::uint8_t a_, b_, c_, d_, e_, f_, h_, l_;
  std::uint16_t sp_, pc_;
};
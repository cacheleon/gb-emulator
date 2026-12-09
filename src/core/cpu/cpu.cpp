#include "core/cpu/cpu.hpp"
#include <cstdint>
#include <stdexcept>

#include "core/bytes.hpp"

bool Cpu::getFlag(Flag flag) const {
  return (this->f_ & static_cast<std::uint8_t>(flag)) != 0;
}

void Cpu::setFlag(Flag flag, bool value) {
  if (value) {
    this->f_ |= static_cast<std::uint8_t>(flag);
  } else {
    this->f_ &= ~static_cast<std::uint8_t>(flag);
  }
}

std::uint8_t Cpu::getReg8(Reg8 reg) const {
  switch (reg) {
    case Reg8::A:
      return this->a_;
    case Reg8::B:
      return this->b_;
    case Reg8::C:
      return this->c_;
    case Reg8::D:
      return this->d_;
    case Reg8::E:
      return this->e_;
    case Reg8::F:
      return this->f_;
    case Reg8::H:
      return this->h_;
    case Reg8::L:
      return this->l_;
    default:
      throw std::runtime_error("Invalid register value");
  }
}

void Cpu::setReg8(Reg8 reg, std::uint8_t value) {
  switch (reg) {
    case Reg8::A:
      this->a_ = value;
      break;
    case Reg8::B:
      this->b_ = value;
      break;
    case Reg8::C:
      this->c_ = value;
      break;
    case Reg8::D:
      this->d_ = value;
      break;
    case Reg8::E:
      this->e_ = value;
      break;
    case Reg8::F:
      this->f_ = value & 0xF0;  // bottom 4 bits are always 0
      break;
    case Reg8::H:
      this->h_ = value;
      break;
    case Reg8::L:
      this->l_ = value;
      break;
    default:
      throw std::runtime_error("Invalid register value");
  }
}

std::uint16_t Cpu::getReg16(Reg16 reg) const {
  switch (reg) {
    case Reg16::AF:
      return bytes::mergeBytes(this->a_, this->f_);
    case Reg16::BC:
      return bytes::mergeBytes(this->b_, this->c_);
    case Reg16::DE:
      return bytes::mergeBytes(this->d_, this->e_);
    case Reg16::HL:
      return bytes::mergeBytes(this->h_, this->l_);
    case Reg16::SP:
      return this->sp_;
    default:
      throw std::runtime_error("Invalid register value");
  }
}

void Cpu::setReg16(Reg16 reg, const std::uint16_t value) {
  uint8_t const low = bytes::lowByte(value);
  uint8_t const high = bytes::highByte(value);

  switch (reg) {
    case Reg16::AF:
      setReg8(Reg8::A, high);
      setReg8(Reg8::F, low);
      break;
    case Reg16::BC:
      setReg8(Reg8::B, high);
      setReg8(Reg8::C, low);
      break;
    case Reg16::DE:
      setReg8(Reg8::D, high);
      setReg8(Reg8::E, low);
      break;
    case Reg16::HL:
      setReg8(Reg8::H, high);
      setReg8(Reg8::L, low);
      break;
    case Reg16::SP:
      this->sp_ = value;
      break;
    default:
      throw std::runtime_error("Invalid register value");
  }
}

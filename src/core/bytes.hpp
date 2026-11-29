#pragma once

#include <cstdint>

namespace bytes {

[[nodiscard]] constexpr uint16_t mergeBytes(const uint8_t high,
                                            const uint8_t low) {
  return static_cast<std::uint16_t>((high << 8) | low);
}

[[nodiscard]] constexpr std::uint8_t lowByte(std::uint16_t value) {
  return static_cast<std::uint8_t>(value & 0xFF);
}

[[nodiscard]] constexpr std::uint8_t highByte(std::uint16_t value) {
  return static_cast<std::uint8_t>(value >> 8);
}

}  // namespace bytes
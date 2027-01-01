// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
// Verifies: REQ-WS2812RMT-015
/**
 * @file log_wrong_parameters.cpp
 * @brief Must NOT compile: a `Log` hook with the wrong parameters is a mistake, not "no hook"
 * (handbook KB-CPP20-007).
 *
 * EXPECT: Log hook must be
 */
#include <cstdint>
#include <span>

#include "ws2812_rmt.hpp"

class WrongHookPort : public ws2812_rmt::GpioInterface<WrongHookPort> {
public:
  bool EnsureInitialized() noexcept {
    return true;
  }
  bool ResolutionHz(uint32_t& hz) noexcept {
    hz = 20'000'000;
    return true;
  }
  bool Transmit(std::span<const uint8_t> wire, const ws2812_rmt::Waveform& wave,
                uint32_t timeout_ms) noexcept {
    static_cast<void>(wire);
    static_cast<void>(wave);
    static_cast<void>(timeout_ms);
    return true;
  }
  void DelayUs(uint32_t us) noexcept {
    static_cast<void>(us);
  }
  void Log(const char* message) noexcept {
    static_cast<void>(message);
  }
};

int main() {
  WrongHookPort port;
  ws2812_rmt::Ws2812Rmt<WrongHookPort, 4> strip(port);
  return static_cast<int>(strip.EnsureInitialized().error);
}

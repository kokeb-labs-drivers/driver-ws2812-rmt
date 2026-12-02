// SPDX-License-Identifier: MIT
// Copyright (c) 2026 The driver-ws2812-rmt authors
/**
 * @file always_false_non_class.cpp
 * @brief Must NOT compile: `detail::kAlwaysFalse` depends on a class (the port or another class of
 * the discarded branch), so `int` does not satisfy its constraint (handbook KB-CPP20-005, -008).
 *
 * EXPECT: ClassType
 */
#include "ws2812_rmt_detail.hpp"

static_assert(!ws2812_rmt::detail::kAlwaysFalse<int>);

int main() {
  return 0;
}

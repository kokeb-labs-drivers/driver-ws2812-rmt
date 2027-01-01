# Verification

**Requirements traced to host tests; not verified on hardware; not certified.**

Each requirement of this component, and the host tests that verify it. This page shows the links
only. The results are in the `traceability` artifact of each CI run, read from that run.

This page is generated from `docs/requirements.yml` and the tags in the tests; do not edit it.

| Count | |
| --- | --- |
| Requirements | 15 |
| Approved by a person | 0 of 15 |
| Safety requirements | 8 |
| With at least one linked test | 15 |
| Verified on hardware | 0 of 15 (not run) |

A link is a claim that the test proves the requirement; a reviewer decides whether it does. The host
tests run against a model written from the datasheet, so a pass says nothing about a real chip.

## Matrix

| Requirement | Linked tests | Hardware |
| --- | --- | --- |
| [REQ-WS2812RMT-001](#req-ws2812rmt-001) | 2 | not run |
| [REQ-WS2812RMT-002](#req-ws2812rmt-002) | 3 | not run |
| [REQ-WS2812RMT-003](#req-ws2812rmt-003) | 2 | not run |
| [REQ-WS2812RMT-004](#req-ws2812rmt-004) | 5 | not run |
| [REQ-WS2812RMT-005](#req-ws2812rmt-005) | 3 | not run |
| [REQ-WS2812RMT-006](#req-ws2812rmt-006) | 2 | not run |
| [REQ-WS2812RMT-007](#req-ws2812rmt-007) | 3 | not run |
| [REQ-WS2812RMT-008](#req-ws2812rmt-008) | 3 | not run |
| [REQ-WS2812RMT-009](#req-ws2812rmt-009) | 1 | not run |
| [REQ-WS2812RMT-010](#req-ws2812rmt-010) | 1 | not run |
| [REQ-WS2812RMT-011](#req-ws2812rmt-011) | 1 | not run |
| [REQ-WS2812RMT-012](#req-ws2812rmt-012) | 3 | not run |
| [REQ-WS2812RMT-013](#req-ws2812rmt-013) | 3 | not run |
| [REQ-WS2812RMT-014](#req-ws2812rmt-014) | 2 | not run |
| [REQ-WS2812RMT-015](#req-ws2812rmt-015) | 10 | not run |

## Start and stop

### REQ-WS2812RMT-001

The constructor does no I/O, and before a successful `EnsureInitialized()` the send and power calls return
`NotInitialized` with no port call.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: The data line or the supply pin is driven before the application started the
  driver.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- Construction does no I/O; calls before EnsureInitialized() return NotInitialized (`tests/test_lifecycle.cpp`)
- TraceWire() sends the bytes as given, GetLastWire() shows what Show() encoded (`tests/test_lifecycle.cpp`)

### REQ-WS2812RMT-002

An invalid `Config` returns `InvalidArgument` with no port call.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- An invalid configuration is refused before any I/O (`tests/test_lifecycle.cpp`)
- Validate() rejects each bad field (`tests/test_lifecycle.cpp`)
- Validate() rejects each inconsistent Custom timing and accepts a consistent one (`tests/test_lifecycle.cpp`)

### REQ-WS2812RMT-003

`EnsureInitialized()` starts the port once, sends nothing and returns `Ok` with no I/O afterwards; a port failure
returns `Bus`, and the next call starts again.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- A failing EnsureInitialized() or ResolutionHz() gives Bus and the next call starts again
  (`tests/test_bus_faults.cpp`)
- EnsureInitialized() starts the port once and resolves the waveform (`tests/test_lifecycle.cpp`)

## Timing

### REQ-WS2812RMT-004

Every waveform given to the port lies inside the timing windows of every document of the named variant, or of the
declared `Custom` window, with the reset above the minimum.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Data Transfer Time, p. 3; the other variants' documents in docs/datasheets.yml
- **Safety requirement.** If it fails: The LEDs decode other bits and show wrong colours with no error.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- Custom with the numbers of a named profile gives that profile's waveform (`tests/test_lifecycle.cpp`)
- Every named variant at every rate: unreachable, or inside every document of the variant
  (`tests/test_waveform.cpp`)
- Every profile window equals the intersection of its documents (`tests/test_timing_models.cpp`)
- Hostile rates: a swept rate never yields an out-of-window waveform (`tests/test_waveform.cpp`)
- The reset is strictly above the minimum and follows reset\_us (`tests/test_waveform.cpp`)

### REQ-WS2812RMT-005

A tick rate that cannot meet the windows fails the start with `TimingUnreachable`, and nothing is sent.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Data Transfer Time, p. 3; design decision

Tests:

- A named variant below kMinResolutionHz is refused: at 10 MHz the V5 profile sits on a window edge and a clock
  error of 1000 ppm leaves it (`tests/test_lifecycle.cpp`)
- A port rate the timing cannot meet gives TimingUnreachable and no frame (`tests/test_lifecycle.cpp`)
- Rates the profile cannot meet are reported, never turned into a bad waveform (`tests/test_waveform.cpp`)

### REQ-WS2812RMT-006

The port is given a largest allowed gap inside a frame that is below the shortest latch time of the variant's
documents.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Data Transfer Time (RES), p. 3; design decision (10 percent margin)
- **Safety requirement.** If it fails: A pause in the stream latches half a frame and the rest stays stale.
- **Code:** `inc/ws2812_rmt_functions.hpp`

Tests:

- The in-frame gap limit stays below the smallest latch time of every document of the variant, with a 10 percent
  margin, at every rate (`tests/test_timing_models.cpp`)
- max\_gap\_ticks is what the port is given: below the smallest latch time of the variant's documents, less 10
  percent (`tests/test_bus_faults.cpp`)

## Frames

### REQ-WS2812RMT-007

`Show()` sends exactly `Length() x ChannelsPerPixel()` bytes, pixel 0 first, in the channel order of the
configuration.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Data transmission method and Composition of 24bit data, p. 4
- **Safety requirement.** If it fails: Colours appear on the wrong pixel or channel.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- A frame is the pixels back to back, pixel 0 first (`tests/test_encode.cpp`)
- All six RGB orders and all twenty-four RGBW orders encode and decode back (`tests/test_encode.cpp`)
- Wire length is pixels times channels; DecodeWire stops at the shorter side (`tests/test_encode.cpp`)

### REQ-WS2812RMT-008

Gamma, then brightness, change the bytes sent, never the stored colours; brightness 255 without gamma sends the
colours unchanged and brightness 0 sends all zeros.

- **Status:** proposed, version 1
- **Source:** Design decision

Tests:

- Brightness 0 and 255, and the gamma-then-brightness order (`tests/test_encode.cpp`)
- Brightness and gamma change what is sent, not what is stored (`tests/test_lifecycle.cpp`)
- Gamma is applied before brightness (`tests/test_colour.cpp`)

### REQ-WS2812RMT-009

A pixel index at or beyond `Length()` returns `InvalidArgument` and changes nothing.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- An index out of range is InvalidArgument and changes nothing (`tests/test_lifecycle.cpp`)

### REQ-WS2812RMT-010

The timeout given to the port is the frame time, rounded up to milliseconds, plus `transmit_slack_ms`.

- **Status:** proposed, version 1
- **Source:** Design decision

Tests:

- The port timeout is the frame time in milliseconds, rounded up, plus the slack (`tests/test_frame.cpp`)

## Faults

### REQ-WS2812RMT-011

A failed or timed-out `Transmit()` returns `Bus`, keeps the pixels and leaves the driver usable.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)
- **Safety requirement.** If it fails: A frame that never reached the LEDs is reported as shown.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- A failed Transmit() leaves the pixels intact; the next Show() latches the same colours
  (`tests/test_bus_faults.cpp`)

### REQ-WS2812RMT-012

After a failed send the next `Show()` or `TraceWire()` first waits longer than one reset time with the line low.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Data Transfer Time (RES), p. 3
- **Safety requirement.** If it fails: The next frame continues the cut one and every pixel is shifted.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- A frame cut mid-way is latched by a reset before the next frame; without it the next frame would be shifted
  (`tests/test_bus_faults.cpp`)
- After a failed send the wait is longer than the reset, also when the reset is not a whole number of microseconds
  (`tests/test_edges.cpp`)
- The reset after a failed send is also inserted before TraceWire(), and once per failure
  (`tests/test_bus_faults.cpp`)

## Power

### REQ-WS2812RMT-013

On a port with `GpioSet()`, `Show()` and `TraceWire()` return `NotPowered` and send nothing until `PowerOn()`
succeeds, and again after `PowerOff()`, also a failed one.

- **Status:** proposed, version 1
- **Source:** WS2812B-V5 V5.0, Absolute Maximum Ratings (logic input voltage), p. 2
- **Safety requirement.** If it fails: DIN is driven into unpowered LEDs, above their absolute maximum rating.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- A failed PowerOff() still refuses to send: the supply state is in doubt (`tests/test_bus_faults.cpp`)
- A port with a supply hook starts unpowered: Show() and TraceWire() before PowerOn() send nothing
  (`tests/test_lifecycle.cpp`)
- After a failed PowerOn() the strip is still unpowered: nothing is sent (`tests/test_lifecycle.cpp`)

### REQ-WS2812RMT-014

Only `PowerOn()` and `PowerOff()` write the supply pin. `PowerOn()` waits `power_on_settle_us`; without `GpioSet()`
both return `Unsupported`.

- **Status:** proposed, version 1
- **Source:** Design decision
- **Safety requirement.** If it fails: The LEDs are powered without the application asking, or are written before
  their supply is up.
- **Code:** `src/ws2812_rmt.ipp`

Tests:

- A failing power pin gives Bus, in both directions (`tests/test_bus_faults.cpp`)
- Power control works with the hook and is Unsupported without it (`tests/test_lifecycle.cpp`)

## Errors and port

### REQ-WS2812RMT-015

A port that lacks a required hook, or has a hook with the wrong signature or without `noexcept`, does not compile.
The power and log hooks are optional.

- **Status:** proposed, version 1
- **Source:** Design decision (Kokeb Labs driver standard)

Tests:

- A port without optional hooks compiles and runs; Log is optional (`tests/test_bus_faults.cpp`)
- compile\_fail\_delay\_us\_narrowed (`tests/compile_fail/delay_us_narrowed.cpp`)
- compile\_fail\_gpio\_set\_returns\_void (`tests/compile_fail/gpio_set_returns_void.cpp`)
- compile\_fail\_gpio\_set\_wrong\_parameters (`tests/compile_fail/gpio_set_wrong_parameters.cpp`)
- compile\_fail\_hook\_not\_noexcept (`tests/compile_fail/hook_not_noexcept.cpp`)
- compile\_fail\_log\_wrong\_parameters (`tests/compile_fail/log_wrong_parameters.cpp`)
- compile\_fail\_missing\_resolution\_hz (`tests/compile_fail/missing_resolution_hz.cpp`)
- compile\_fail\_not\_a\_port (`tests/compile_fail/not_a_port.cpp`)
- compile\_fail\_port\_without\_delay (`tests/compile_fail/port_without_delay.cpp`)
- compile\_fail\_transmit\_narrowed (`tests/compile_fail/transmit_narrowed.cpp`)

# TODOS — Hichord Micro Synth

Items considered during /plan-eng-review on 2026-06-28. Each has full context for
pickup in a future session. Items marked [v1] were promoted to v1 scope during review.

---

## [v2] Per-Pad LED Indicators

**What:** 12 WS2812B addressable RGB LEDs, one per chord pad.
**Why:** Visual feedback — glowing pad when chord is held is significantly more
compelling in a demo video than a button click alone. Makes the "whoa moment" visible
on camera, not just audible.
**Pros:** ~$3 in parts. One GPIO pin (bit-bang or SPI DMA). libDaisy supports
WS2812 via DaisySP's LED libraries. Visual impact is disproportionately high for demo.
**Cons:** WS2812 requires 800kHz one-wire timing — must run in a timer interrupt or
SPI DMA, NOT in the audio callback. Adds 12 SMD footprints to the PCB (more soldering).
Risk: incorrect timing corrupts all LED output with no obvious error.
**Context:** WS2812B LEDs are 5V devices but Daisy Seed is 3.3V — may need a level
shifter (74HCT1G08 or 74AHCT125) on the data line. Add this to the schematic before
ordering. The LED chain should run during STOP button press or main loop, never ISR.
**Depends on:** v1 PCB working cleanly. Don't add LED complexity until audio + looper
are proven on real hardware.

---

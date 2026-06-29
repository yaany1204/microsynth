# Build Log

Hichord-style Micro Synth — running log of what worked, what needed revision, and what was learned.
This file is the portfolio artifact. Be honest: v2 revisions aren't failures, they're expected.

---

## Phase 0: Design (complete)

- Design doc written via /office-hours + hardened through /plan-eng-review
- 8 engineering issues caught and fixed before a single line of firmware was written
- Key decisions: 2 looper buttons added, waveform morph replaces toggle switch,
  MIDI out + key transposition added to v1 scope
- See DESIGN.md for full spec

**PCB Gate status:** [ ] NOT YET PASSED — KiCad layout blocked until SDRAM validated

---

## Phase 1: Firmware (in progress)

### SDRAM PCB Gate [ ] NOT PASSED

**Required:** Write a 30-second stereo buffer to SDRAM circular buffer via DMA,
read it back, verify zero corruption. Confirm with Saleae logic analyzer.
Log result here before opening KiCad.

```
Date attempted: 
Result: 
Saleae trace: 
Notes: 
```

### Unit tests [ ] NOT STARTED

Run on PC before touching hardware:
- [ ] test_chord: all 12 pads × 4 notes pass range/duplicate/transpose checks
- [ ] test_looper: all 8 LooperState transitions correct
- [ ] test_smoother: IIR smoother converges within N samples (to be written)

### On-device breadboard validation

See docs/test-plan.md for full procedure.

- [ ] A1: SDRAM 30-sec buffer (PCB gate)
- [ ] A2: I2C OLED communication
- [ ] A3: Button matrix ghosting (3-pad simultaneous)
- [ ] A4: ADC noise floor (5 channels, stationary)
- [ ] A5: Waveform morph sweep (no zipper noise)
- [ ] B1: 12 pads in-tune (±5 cents, measured with GuitarTuna)
- [ ] B2: 2-slot active-chord register (3rd pad evicts oldest)
- [ ] C1: Full looper cycle (REC → PLAY → OVERDUB → STOP)
- [ ] C2: Buffer clear (long-press STOP)
- [ ] C3: 30-second loop capacity

---

## Phase 2: PCB Design (not started)

**BLOCKED until SDRAM gate passes.**

- [ ] KiCad schematic complete
- [ ] DFM check passed
- [ ] Ordered from JLCPCB

---

## Phase 3: Assembly + Debug (not started)

- [ ] Boards received
- [ ] Castellated edge practice run (spare Daisy Seed)
- [ ] Assembly complete
- [ ] All Phase 1 tests re-run on real PCB
- [ ] v2 ordered if needed

---

## Phase 4: Polish (not started)

- [ ] 3D printed enclosure designed
- [ ] 60-second demo video recorded
- [ ] GitHub repo published (KiCad files, gerbers, firmware, this log)
- [ ] Hackaday.io project page (optional)

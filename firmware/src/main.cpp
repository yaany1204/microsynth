// Hichord-style micro synth — main entry point
// Platform: Daisy Seed (ARM Cortex-M7, 96kHz/24-bit)
// Firmware: libDaisy + DaisySP
//
// Architecture:
//   AudioCallback (ISR): oscillators, filter, envelope, reverb, SDRAM looper DMA
//   Main loop: button matrix scan, ADC reads, OLED dirty-flag update, MIDI send
//
// See DESIGN.md for full spec and firmware footgun list.

#include "daisy_seed.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

DaisySeed hw;

// TODO T6: implement LooperState enum class and switch statement
// TODO T5: implement waveform morph (2-oscillator crossfade per voice)
// TODO T2: add IIR ADC smoother per knob
// TODO T8: add display_dirty flag — never call OLED Update() unconditionally
// TODO T10: add MIDI out via hw.usart (USART2)
// TODO T11: add int8_t transpose_offset for semitone transposition

static void AudioCallback(AudioHandle::InputBuffer in,
                          AudioHandle::OutputBuffer out,
                          size_t size)
{
    // TODO: chord oscillators, filter, envelope, reverb, SDRAM looper
    for (size_t i = 0; i < size; i++) {
        out[0][i] = 0.f;
        out[1][i] = 0.f;
    }
}

int main()
{
    hw.Init();
    hw.SetAudioBlockSize(48);
    hw.StartAudio(AudioCallback);

    while (true) {
        // TODO: button matrix scan (never sleep() or HAL_Delay() here)
        // TODO: ADC reads -> IIR smooth -> parameter array
        // TODO: looper button debounce -> LooperState transitions
        // TODO: if (display_dirty) { oled.Update(); display_dirty = false; }
    }
}

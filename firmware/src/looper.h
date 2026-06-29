// Looper state machine — SDRAM circular buffer
// See DESIGN.md for state transition diagram and critical footguns.
//
// CRITICAL: Looper uses SDRAM DMA, NOT DaisySP DelayLine.
// CRITICAL: Call SCB_InvalidateDCache_by_Addr() after every DMA write.
// Memory: 30sec x 96kHz x 2ch x 3bytes = 16.5MB of 64MB SDRAM (26% utilization).

#pragma once

// TODO T6: implement full state machine with switch statement
// TODO T2 unit test: all 8 state transitions correct (see docs/test-plan.md T2)

enum class LooperState {
    IDLE,     // silent, buffer may contain audio
    REC,      // recording to SDRAM circular buffer via DMA
    PLAY,     // playing back from SDRAM buffer
    OVERDUB,  // playing back + recording new layer simultaneously
};

// State transition summary (see DESIGN.md for full ASCII diagram):
//   IDLE   + [RECORD press]       -> REC
//   REC    + [RECORD press]       -> PLAY
//   PLAY   + [RECORD press]       -> OVERDUB
//   OVERDUB+ [RECORD press]       -> PLAY
//   PLAY   + [STOP short press]   -> IDLE
//   OVERDUB+ [STOP short press]   -> IDLE
//   PLAY   + [STOP long press]    -> IDLE + clear buffer
//   OVERDUB+ [STOP long press]    -> IDLE + clear buffer

class Looper {
public:
    void Init(float* sdram_buffer, size_t buffer_samples);
    void ProcessSample(float in_l, float in_r, float* out_l, float* out_r);
    void OnRecordPress();
    void OnStopPress(bool long_press);
    LooperState GetState() const { return state_; }

private:
    LooperState state_ = LooperState::IDLE;
    float* buf_ = nullptr;
    size_t buf_len_ = 0;
    size_t write_pos_ = 0;
    size_t read_pos_ = 0;
    size_t loop_end_ = 0;
};

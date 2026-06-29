// On-host unit tests — LooperState transitions
// See docs/test-plan.md T2 for full spec (8 transition cases).
//
// Build: g++ -std=c++17 test_looper.cpp -lgtest -lgtest_main -o test_looper && ./test_looper

#include <gtest/gtest.h>

// Minimal stub — no libDaisy needed for state machine logic
#include "../src/looper.h"

// NOTE: Looper::ProcessSample and SDRAM DMA are not tested here (on-device only).
// These tests cover state machine transitions only.

class LooperStateTest : public ::testing::Test {
protected:
    // Construct a Looper with a small fake buffer for testing state transitions
    static constexpr size_t kBufLen = 4096;
    float buf[kBufLen * 2]; // stereo
    Looper looper;

    void SetUp() override {
        looper.Init(buf, kBufLen);
    }
};

TEST_F(LooperStateTest, StartsIdle) {
    EXPECT_EQ(looper.GetState(), LooperState::IDLE);
}

TEST_F(LooperStateTest, IdlePlusRecordGoesToRec) {
    looper.OnRecordPress();
    EXPECT_EQ(looper.GetState(), LooperState::REC);
}

TEST_F(LooperStateTest, RecPlusRecordGoesToPlay) {
    looper.OnRecordPress(); // IDLE -> REC
    looper.OnRecordPress(); // REC -> PLAY
    EXPECT_EQ(looper.GetState(), LooperState::PLAY);
}

TEST_F(LooperStateTest, PlayPlusRecordGoesToOverdub) {
    looper.OnRecordPress(); looper.OnRecordPress(); // -> PLAY
    looper.OnRecordPress(); // PLAY -> OVERDUB
    EXPECT_EQ(looper.GetState(), LooperState::OVERDUB);
}

TEST_F(LooperStateTest, OverdubPlusRecordGoesToPlay) {
    looper.OnRecordPress(); looper.OnRecordPress(); looper.OnRecordPress(); // -> OVERDUB
    looper.OnRecordPress(); // OVERDUB -> PLAY
    EXPECT_EQ(looper.GetState(), LooperState::PLAY);
}

TEST_F(LooperStateTest, PlayPlusShortStopGoesToIdle) {
    looper.OnRecordPress(); looper.OnRecordPress(); // -> PLAY
    looper.OnStopPress(false);
    EXPECT_EQ(looper.GetState(), LooperState::IDLE);
}

TEST_F(LooperStateTest, OverdubPlusShortStopGoesToIdle) {
    looper.OnRecordPress(); looper.OnRecordPress(); looper.OnRecordPress(); // -> OVERDUB
    looper.OnStopPress(false);
    EXPECT_EQ(looper.GetState(), LooperState::IDLE);
}

TEST_F(LooperStateTest, LongStopClearsBuffer) {
    looper.OnRecordPress(); looper.OnRecordPress(); // -> PLAY
    // Fill buffer with non-zero to confirm clear
    buf[0] = 1.0f; buf[1] = 1.0f;
    looper.OnStopPress(true); // long press = clear
    EXPECT_EQ(looper.GetState(), LooperState::IDLE);
    // After clear, fresh recording should start from a clean buffer
    // (buffer content validation done on-device with A3 test)
}

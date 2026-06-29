// On-host unit tests — chord MIDI table
// Run on PC (no hardware needed): stub out libDaisy headers, compile with g++
// See docs/test-plan.md T1 for full test spec.
//
// Build: g++ -std=c++17 test_chord.cpp -lgtest -lgtest_main -o test_chord && ./test_chord

#include <gtest/gtest.h>
#include "../src/chord_table.h"

// T1a: all note values in valid MIDI range [21, 108] (ignore 0 = silence)
TEST(ChordTable, AllNotesInValidRange) {
    for (int pad = 0; pad < 12; pad++) {
        for (int voice = 0; voice < 4; voice++) {
            uint8_t note = CHORD_MIDI[pad][voice];
            if (note == 0) continue; // 0 = voice not used
            EXPECT_GE(note, 21) << "pad " << pad << " voice " << voice << " below A0";
            EXPECT_LE(note, 108) << "pad " << pad << " voice " << voice << " above C8";
        }
    }
}

// T1b: no duplicate note numbers within a single pad
TEST(ChordTable, NoDuplicateNotesPerPad) {
    for (int pad = 0; pad < 12; pad++) {
        for (int v1 = 0; v1 < 4; v1++) {
            for (int v2 = v1 + 1; v2 < 4; v2++) {
                if (CHORD_MIDI[pad][v1] == 0 || CHORD_MIDI[pad][v2] == 0) continue;
                EXPECT_NE(CHORD_MIDI[pad][v1], CHORD_MIDI[pad][v2])
                    << "pad " << pad << " has duplicate note at voices " << v1 << " and " << v2;
            }
        }
    }
}

// T1c: transpose +5 semitones shifts all non-zero notes up by 5
TEST(ChordTable, TransposeOffsetShiftsNotes) {
    int8_t offset = 5;
    for (int pad = 0; pad < 12; pad++) {
        for (int voice = 0; voice < 4; voice++) {
            uint8_t base = CHORD_MIDI[pad][voice];
            if (base == 0) continue;
            uint8_t transposed = base + offset;
            EXPECT_EQ(transposed, base + 5);
            EXPECT_LE(transposed, 108) << "pad " << pad << " voice " << voice
                                       << " overflows at +5 transpose";
        }
    }
}

// T1d: transpose clamped at +6 (max) — no note should overflow uint8 at +6
TEST(ChordTable, MaxTransposeNoCrash) {
    int8_t offset = 6;
    for (int pad = 0; pad < 12; pad++) {
        for (int voice = 0; voice < 4; voice++) {
            uint8_t base = CHORD_MIDI[pad][voice];
            if (base == 0) continue;
            EXPECT_LE(base + offset, 127) << "pad " << pad << " voice " << voice
                                          << " exceeds MIDI max at +6 transpose";
        }
    }
}

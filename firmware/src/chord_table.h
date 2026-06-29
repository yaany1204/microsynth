// Chord MIDI note table — 12 pads x 4 voices
// Root: C major diatonic (7 chords) + 5 alternates
// Voice layout: [root, third, fifth, reserved_for_7th]
// Unison/unused voices = 0 (silence that voice)
//
// Apply transpose_offset before passing to mtof():
//   float freq = mtof(CHORD_MIDI[pad][voice] + transpose_offset);
//
// MIDI note numbers: C4=60, D4=62, E4=64, F4=65, G4=67, A4=69, B4=71
// Validate with on-host unit test T1 (all notes in range 21-108, no duplicates per pad)

#pragma once
#include <cstdint>

// TODO T1 (unit test): verify all 48 note values are in range [21, 108]
// TODO T1 (unit test): verify no pad has duplicate note numbers
// TODO T11: apply int8_t transpose_offset before calling mtof()

// Pad assignments (fill in during Week 1-2 music theory phase):
// 0=C maj, 1=D min, 2=E min, 3=F maj, 4=G maj, 5=A min, 6=B dim,
// 7-11 = alternates (pentatonic variants + 2 user-assignable)

static constexpr uint8_t CHORD_MIDI[12][4] = {
    // pad  root  3rd   5th   (4th voice = 0 until 7th chords added)
    /* 0  C  */ { 60,   64,   67,   0  },  // C major
    /* 1  Dm */ { 62,   65,   69,   0  },  // D minor
    /* 2  Em */ { 64,   67,   71,   0  },  // E minor
    /* 3  F  */ { 65,   69,   72,   0  },  // F major
    /* 4  G  */ { 67,   71,   74,   0  },  // G major
    /* 5  Am */ { 69,   72,   76,   0  },  // A minor
    /* 6  Bdim*/{ 71,   74,   77,   0  },  // B diminished
    /* 7     */ { 60,   63,   67,   0  },  // C minor (alternate)
    /* 8     */ { 62,   66,   69,   0  },  // D major (alternate)
    /* 9     */ { 64,   68,   71,   0  },  // E major (alternate)
    /* 10    */ { 67,   70,   74,   0  },  // G minor (alternate)
    /* 11    */ { 69,   73,   76,   0  },  // A major (alternate)
};

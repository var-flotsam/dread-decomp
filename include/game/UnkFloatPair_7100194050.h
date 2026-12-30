#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFloatPair_7100194050 {
    f32 first;
    f32 second;

    UnkFloatPair_7100194050() {}
    UnkFloatPair_7100194050(f32 a, f32 b) : first(a), second(b) {}
    UnkFloatPair_7100194050(const UnkFloatPair_7100194050& other) : first(other.first), second(other.second) {}
    UnkFloatPair_7100194050& operator=(const UnkFloatPair_7100194050& other) {
        first = other.first;
        second = other.second;
        return *this;
    }
};

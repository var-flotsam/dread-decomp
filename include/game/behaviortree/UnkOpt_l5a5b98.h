#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

template <class T>
struct UnkOpt_l5a5b98 {
    T value;
    bool has;

    void Set(const T& v) {
        value = v;
        has = true;
    }
};

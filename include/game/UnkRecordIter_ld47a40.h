#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkShapeRecord_ld47a40;

struct UnkRecordIter_ld47a40 {
    UnkShapeRecord_ld47a40** it;
    UnkShapeRecord_ld47a40** last;

    // Moves to the first filled slot from the current one; false once past the end.
    bool FindLive() {
        while (it != last) {
            if (*it)
                return true;
            ++it;
        }
        return false;
    }
};
